/* Disposable diagnostic probe for GOAL 024 — original code, no device identifiers. */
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
#include <sys/wait.h>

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
    void *map1 = MAP_FAILED;
    void *map2 = MAP_FAILED;
    off_t off;
    long len;
    pid_t pid;
    int st = 0;
    int rc;

    setvbuf(stdout, NULL, _IONBF, 0);

    fd = open(dev, O_RDWR | O_CLOEXEC);
    printf("open_rc=%d\n", fd);
    if (fd < 0) {
        printf("open_errno=%d\n", errno);
        return 1;
    }

    memset(&req, 0, sizeof(req));
    req.size = pg;
    rc = ioctl(fd, IOCTL_KGSL_GPUMEM_ALLOC_ID, &req);
    printf("alloc_rc=%d id=%u gpuaddr=0x%lx mmapsize=%lu\n",
           rc, req.id, req.gpuaddr, req.mmapsize);
    if (rc != 0) {
        printf("alloc_errno=%d\n", errno);
        close(fd);
        return 1;
    }

    off = (off_t)req.id << 12;
    len = (long)(req.mmapsize ? req.mmapsize : pg);

    map1 = mmap(NULL, len, PROT_READ | PROT_WRITE, MAP_SHARED, fd, off);
    printf("mmap1=%d\n", map1 == MAP_FAILED ? -1 : 0);
    if (map1 == MAP_FAILED) {
        printf("mmap1_errno=%d\n", errno);
    }

    pid = fork();
    printf("fork_rc=%d\n", pid);
    if (pid < 0) {
        printf("fork_errno=%d\n", errno);
    } else if (pid == 0) {
        close(fd);
        _exit(0);
    } else {
        waitpid(pid, &st, 0);
        printf("child_status=0x%x\n", st);

        map2 = mmap(NULL, len, PROT_READ | PROT_WRITE, MAP_SHARED, fd, off);
        printf("mmap2=%d\n", map2 == MAP_FAILED ? -1 : 0);
        if (map2 == MAP_FAILED) {
            printf("mmap2_errno=%d\n", errno);
        }
    }

    if (map1 != MAP_FAILED) {
        munmap(map1, len);
    }
    if (map2 != MAP_FAILED) {
        munmap(map2, len);
    }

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
