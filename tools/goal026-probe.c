/* Disposable diagnostic probe for GOAL 026 — original code, no device identifiers. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/mman.h>

struct kgsl_map_user_mem {
    int fd;
    unsigned long gpuaddr;
    size_t len;
    size_t offset;
    unsigned long hostptr;
    int memtype;
    unsigned int flags;
};

#define IOCTL_KGSL_MAP_USER_MEM 0xc0300915UL
#define KGSL_USER_MEM_TYPE_ADDR 2
#define KGSL_MEMFLAGS_USERMEM_ADDR 0x60U
#define KGSL_MEMFLAGS_USE_CPU_MAP 0x10000000ULL

static int do_map(int fd, void *p, unsigned long *out) {
    struct kgsl_map_user_mem req;
    memset(&req, 0, sizeof(req));
    req.fd = -1;
    req.hostptr = (unsigned long)p;
    req.len = 4096;
    req.offset = 0;
    req.memtype = KGSL_USER_MEM_TYPE_ADDR;
    req.flags = KGSL_MEMFLAGS_USERMEM_ADDR | (unsigned int)KGSL_MEMFLAGS_USE_CPU_MAP;
    int rc = ioctl(fd, IOCTL_KGSL_MAP_USER_MEM, &req);
    if (out) {
        *out = req.gpuaddr;
    }
    return rc;
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    int fd = open("/dev/kgsl-3d0", O_RDWR | O_CLOEXEC);
    printf("open_rc=%d\n", fd);
    if (fd < 0) {
        printf("open_errno=%d\n", errno);
        return 1;
    }

    void *p1 = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    void *p2 = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    printf("p1=%p p2=%p\n", p1, p2);

    unsigned long g1 = 0, g2 = 0, g3 = 0;

    int r1 = do_map(fd, p1, &g1);
    printf("map1_rc=%d gpuaddr1=0x%lx\n", r1, g1);
    if (r1) printf("map1_errno=%d\n", errno);

    int r2 = do_map(fd, p1, &g2);
    printf("map2_same_rc=%d gpuaddr2=0x%lx\n", r2, g2);
    if (r2) printf("map2_errno=%d\n", errno);

    int r3 = do_map(fd, p2, &g3);
    printf("map3_other_rc=%d gpuaddr3=0x%lx\n", r3, g3);
    if (r3) printf("map3_errno=%d\n", errno);

    munmap(p1, 4096);
    munmap(p2, 4096);
    close(fd);
    return 0;
}
