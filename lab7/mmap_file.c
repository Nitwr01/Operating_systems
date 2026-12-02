#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main(void)
{
    const char *filename = "mapped_demo.txt";
    const char message[] = "This text was written through mmap().\n";
    const size_t map_size = sizeof(message) - 1;
    int fd = open(filename, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    if (ftruncate(fd, (off_t)map_size) == -1) {
        perror("ftruncate");
        close(fd);
        return 1;
    }

    char *mapped = mmap(NULL, map_size, PROT_READ | PROT_WRITE,
                        MAP_SHARED, fd, 0);
    if (mapped == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return 1;
    }

    printf("Process ID: %ld\n", (long)getpid());
    printf("Mapped address: %p\n", (void *)mapped);
    printf("Writing to the mapped memory...\n");

    memcpy(mapped, message, map_size);

    if (msync(mapped, map_size, MS_SYNC) == -1) {
        perror("msync");
        munmap(mapped, map_size);
        close(fd);
        return 1;
    }

    printf("Mapping is active for 15 seconds. Inspect it from another terminal.\n");
    sleep(15);

    if (munmap(mapped, map_size) == -1) {
        perror("munmap");
        close(fd);
        return 1;
    }
    close(fd);

    printf("Mapping released with munmap().\n");
    printf("Check the saved file with: cat %s\n", filename);
    return 0;
}
