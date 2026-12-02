/* 8. write() - writes bytes from a buffer to a file descriptor */
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(void)
{
    int fd = open("student.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd == -1) { perror("open"); return 1; }

    char message[] = "Hello from Nijat!\n";                 /* Task 2: changed message */
    int n = write(fd, message, strlen(message));
    printf("Bytes written: %d (message length %zu)\n", n, strlen(message));

    char second[] = "This is the second message.\n";       /* Task 3: second write() */
    n = write(fd, second, strlen(second));
    printf("Bytes written: %d (message length %zu)\n", n, strlen(second));

    close(fd);
    return 0;
}
