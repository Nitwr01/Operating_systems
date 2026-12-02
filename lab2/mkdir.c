/* 11. mkdir() - creates a directory (second run fails with EEXIST) */
#include <stdio.h>
#include <sys/stat.h>

int main(void)
{
    if (mkdir("my_lab", 0755) == -1) {
        perror("mkdir");
        return 1;
    }
    printf("Directory created.\n");
    return 0;
}
