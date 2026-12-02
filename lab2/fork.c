/* 1. fork() - creates a new child process */
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    /* Task 2: this printf runs in BOTH processes -> printed twice */
    printf("After fork(): this line is printed by PID %d\n", getpid());

    /* Task 3: print getpid() in both parent and child */
    if (pid == 0)
        printf("I am the child.  PID = %d, parent PID = %d\n", getpid(), getppid());
    else
        printf("I am the parent. PID = %d, child PID = %d\n", getpid(), pid);

    return 0;
}
