#include <stdio.h>
#include <unistd.h>

int main(void)
{
    char *args[] = {"echo", "Hello from execve.c", NULL};
    execv("/bin/echo", args);
    perror("execv failed");
    return 1;
}
