/* 12. rmdir() - removes an EMPTY directory (fails with ENOTEMPTY otherwise) */
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    if (rmdir("my_lab") == -1) {
        perror("rmdir");
        return 1;
    }
    printf("Directory removed.\n");
    return 0;
}
