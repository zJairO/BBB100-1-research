/* Disposable diagnostic probe for GOAL 027 — original code, no device identifiers. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/mman.h>

struct kgsl_gpumem_alloc_id {
    unsigned int id;
    unsigned int flags;
    unsigned long size;
    unsigned long mmapsize;
    unsigned long gpuaddr;
    unsigned long __pad[2];
};

struct kgsl_gpumem_free_id {
    unsigned int id;
    unsigned int pad;
};

#define IOCTL_KGSL_GPUMEM_ALLOC_ID 0xc0300934UL
#define IOCTL_KGSL_GPUMEM_FREE_ID  0x40080935UL

int main(void) {
    const char *dev = "/dev/kgsl-3d0";
    const unsigned long pg = 4096;
    int fd;
    struct kgsl_gpumem_alloc_id req;
    struct kgsl_gpumem_free_id fre;
    off_t off;
    long full;
    void *m1;
    void *m2;
    int rc;

    setvbuf(stdout, NULL, _IONBF, 0);

    fd = open(dev, O_RDWR | O_CLOEXEC);
    printf("open_rc=%d\n", fd);
    if (fd < 0) {
        printf("open_errno=%d\n", errno);
        return 1;
    }

    memset(&req, 0, sizeof(req));
    req.size = 3 * pg;
    rc = ioctl(fd, IOCTL_KGSL_GPUMEM_ALLOC_ID, &req);
    printf("alloc_rc=%d id=%u gpuaddr=0x%lx mmapsize=%lu\n",
           rc, req.id, req.gpuaddr, req.mmapsize);
    if (rc != 0) {
        printf("alloc_errno=%d\n", errno);
        close(fd);
        return 1;
    }

    off = (off_t)req.id << 12;
    full = (long)(req.mmapsize ? req.mmapsize : (3 * pg));
    if (full < 3 * (long)pg) {
        printf("mmapsize_too_small=%ld\n", full);
        memset(&fre, 0, sizeof(fre));
        fre.id = req.id;
        ioctl(fd, IOCTL_KGSL_GPUMEM_FREE_ID, &fre);
        close(fd);
        return 1;
    }

    m1 = mmap(NULL, full, PROT_READ | PROT_WRITE, MAP_SHARED, fd, off);
    printf("mmap1=%d\n", m1 == MAP_FAILED ? -1 : 0);
    if (m1 == MAP_FAILED) {
        printf("mmap1_errno=%d\n", errno);
        memset(&fre, 0, sizeof(fre));
        fre.id = req.id;
        ioctl(fd, IOCTL_KGSL_GPUMEM_FREE_ID, &fre);
        close(fd);
        return 1;
    }

    /* Split the VMA by unmapping the middle page. */
    munmap((char *)m1 + pg, pg);

    /* Close the left VMA; the right VMA still references the shared entry. */
    munmap(m1, pg);

    m2 = mmap(NULL, full, PROT_READ | PROT_WRITE, MAP_SHARED, fd, off);
    printf("mmap2=%d\n", m2 == MAP_FAILED ? -1 : 0);
    if (m2 == MAP_FAILED) {
        printf("mmap2_errno=%d\n", errno);
    }

    if (m2 != MAP_FAILED) {
        munmap(m2, full);
    }
    munmap((char *)m1 + 2 * pg, full - 2 * (long)pg);

    memset(&fre, 0, sizeof(fre));
    fre.id = req.id;
    rc = ioctl(fd, IOCTL_KGSL_GPUMEM_FREE_ID, &fre);
    printf("free_rc=%d\n", rc);
    if (rc != 0) {
        printf("free_errno=%d\n", errno);
    }

    close(fd);
    return 0;
}
