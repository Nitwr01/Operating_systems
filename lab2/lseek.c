/* 9. lseek() - moves the file position
 * Usage: ./lseek [offset]   (default 5; try 0 and 10)
 */
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    off_t offset = (argc > 1) ? atol(argv[1]) : 5;

    int fd = open("student.txt", O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd == -1) { perror("open"); return 1; }

    write(fd, "AAAA BBBB CCCC", 14);
    lseek(fd, offset, SEEK_SET);
    write(fd, "XXX", 3);

    /* show the result */
    char buf[32] = {0};
    lseek(fd, 0, SEEK_SET);
    read(fd, buf, sizeof(buf) - 1);
    printf("offset %ld -> %s\n", (long)offset, buf);

    close(fd);
    return 0;
}
