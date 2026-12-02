/* 13. link() - creates a hard link (same inode, not a copy) */
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    if (link("student.txt", "student_copy.txt") == -1) {
        perror("link");
        return 1;
    }
    printf("Link created.\n");
    return 0;
}
