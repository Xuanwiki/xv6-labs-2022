// user/sysinfotest.c
#include "kernel/param.h"
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/sysinfo.h"

int
main(int argc, char *argv[])
{
    struct sysinfo info;
    
    printf("Testing sysinfo...\n");
    
    // 直接测试 sysinfo，不涉及内存分配
    if (sysinfo(&info) < 0) {
        printf("sysinfo system call failed\n");
        exit(1);
    }
    
    printf("Free memory: %d bytes\n", info.freemem);
    printf("Number of processes: %d\n", info.nproc);
    
    if (info.freemem > 0 && info.nproc > 0) {
        printf("sysinfotest: OK\n");
        exit(0);
    } else {
        printf("sysinfotest: FAILED\n");
        exit(1);
    }
}