/* 5. open() - opens a file and returns a file descriptor */
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    int fd = open("student.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd == -1) { perror("open"); return 1; }
    printf("File opened. File descriptor = %d\n", fd);   /* usually 3 (0,1,2 = stdin/out/err) */
    close(fd);
    return 0;
}
