/* 18. chmod() - changes permission bits. Check with: ls -l student.txt */
#include <stdio.h>
#include <sys/stat.h>

int main(void)
{
    if (chmod("student.txt", 0600) == -1) {     /* rw------- ; try 0644 -> rw-r--r-- */
        perror("chmod");
        return 1;
    }
    printf("Permissions changed.\n");
    return 0;
}
