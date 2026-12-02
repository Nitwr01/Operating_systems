/* 6. close() - closes a file descriptor */
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    int fd = open("student.txt", O_RDONLY);
    if (fd == -1) { perror("open"); return 1; }
    printf("Opened with fd = %d\n", fd);

    if (close(fd) == -1) { perror("close"); return 1; }
    printf("File closed.\n");

    /* Task 2: closing the same fd twice -> EBADF (Bad file descriptor) */
    if (close(fd) == -1)
        perror("second close");
    return 0;
}
