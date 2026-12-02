/* 7. read() - reads bytes from a file descriptor into a buffer
 * First: echo "Hello Linux students, this is a test file." > student.txt
 */
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 10                     /* Task 3: 100 -> 10, only 9 bytes are read */

int main(void)
{
    int fd = open("student.txt", O_RDONLY);
    if (fd == -1) { perror("open"); return 1; }

    char buffer[BUF_SIZE];
    int n = read(fd, buffer, sizeof(buffer) - 1);
    if (n == -1) { perror("read"); close(fd); return 1; }
    buffer[n] = '\0';

    printf("Bytes read: %d\n", n);
    printf("Content: %s\n", buffer);
    close(fd);
    return 0;
}
