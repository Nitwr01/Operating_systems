/* 14. unlink() - removes a directory entry (name), data stays while another link exists */
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    if (unlink("student_copy.txt") == -1) {
        perror("unlink");
        return 1;
    }
    printf("Directory entry removed.\n");
    return 0;
}
