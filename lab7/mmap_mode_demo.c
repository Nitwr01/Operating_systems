#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc != 2 || (strcmp(argv[1], "shared") != 0 &&
                      strcmp(argv[1], "private") != 0)) {
        fprintf(stderr, "Usage: %s shared|private\n", argv[0]);
        return 1;
    }

    const char *filename = "map_mode.txt";
    int is_shared = strcmp(argv[1], "shared") == 0;
    int fd = open(filename, O_RDWR);
    if (fd == -1) {
        perror("open map_mode.txt (create it first with printf)");
        return 1;
    }

    struct stat st;
    if (fstat(fd, &st) == -1 || st.st_size == 0) {
        perror("fstat or empty file");
        close(fd);
        return 1;
    }
    size_t map_size = (size_t)st.st_size;

    int map_flags = is_shared ? MAP_SHARED : MAP_PRIVATE;
    char *mapped = mmap(NULL, map_size, PROT_READ | PROT_WRITE,
                        map_flags, fd, 0);
    if (mapped == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return 1;
    }

    const char *replacement = is_shared ? "SHARED!!\n" : "PRIVATE!\n";
    if (map_size != strlen(replacement)) {
        fprintf(stderr, "The file must contain exactly %zu bytes. Reset it first.\n",
                strlen(replacement));
        munmap(mapped, map_size);
        close(fd);
        return 1;
    }

    memcpy(mapped, replacement, map_size);
    if (is_shared && msync(mapped, map_size, MS_SYNC) == -1) {
        perror("msync");
        munmap(mapped, map_size);
        close(fd);
        return 1;
    }

    printf("Wrote through MAP_%s.\n", is_shared ? "SHARED" : "PRIVATE");

    if (munmap(mapped, map_size) == -1) {
        perror("munmap");
        close(fd);
        return 1;
    }
    close(fd);
    printf("Mapping released.\n");
    return 0;
}
