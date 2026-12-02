#define _DEFAULT_SOURCE
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

int main(void)
{
    long page_size = sysconf(_SC_PAGESIZE);
    if (page_size == -1) {
        perror("sysconf");
        return 1;
    }

    char *memory = mmap(NULL, (size_t)page_size,
                        PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (memory == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    strcpy(memory, "This page was initially read-write.");
    printf("Before mprotect: %s\n", memory);

    if (mprotect(memory, (size_t)page_size, PROT_READ) == -1) {
        perror("mprotect");
        munmap(memory, (size_t)page_size);
        return 1;
    }

    printf("After mprotect: memory is now read-only.\n");
    printf("Reading still works: %s\n", memory);

    if (munmap(memory, (size_t)page_size) == -1) {
        perror("munmap");
        return 1;
    }
    printf("Memory released.\n");
    return 0;
}
