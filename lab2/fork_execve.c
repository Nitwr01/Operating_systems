/* 3.4  fork() + execve(): only the child runs another program */
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        char *args[] = {"echo", "Child is now running /bin/echo", NULL};
        execve("/bin/echo", args, NULL);
        perror("execve");
        return 1;
    }

    waitpid(pid, NULL, 0);
    printf("Parent (PID %d) is still running after the child finished.\n", getpid());
    return 0;
}
