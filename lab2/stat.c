/* 10. stat() - file information (size, permissions) */
#include <stdio.h>
#include <sys/stat.h>

int main(void)
{
    struct stat info;
    if (stat("student.txt", &info) == -1) { perror("stat"); return 1; }
    printf("File size: %ld bytes\n", (long)info.st_size);   /* same as size in ls -l */
    printf("Permissions: %o\n", info.st_mode & 0777);
    return 0;
}
