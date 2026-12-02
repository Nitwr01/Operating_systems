/* 3. execve() - replaces the current program with another executable */
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    char *args[] = {"echo", "Hello from execve() - Nijat", NULL};   /* Task 2: changed message */
    printf("Before execve()\n");
    fflush(stdout);
    execve("/bin/echo", args, NULL);
    /* Task 3: reached only if execve() fails */
    perror("execve");
    return 1;
}
