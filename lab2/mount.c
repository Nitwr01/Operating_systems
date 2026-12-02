/* 15. mount() - concept only (privileged call). Inspect mounts with: findmnt */
#include <stdio.h>

int main(void)
{
    printf("mount() is a privileged Linux system call.\n");
    printf("It attaches a file system to a mount point.\n");
    printf("It normally requires a real Linux environment and appropriate privileges.\n");
    return 0;
}
