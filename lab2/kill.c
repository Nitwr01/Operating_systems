/* 19. kill() - prints its PID and waits; stop it from another terminal: kill <PID> */
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    printf("My PID is %d\n", getpid());
    printf("Keep this program running while you inspect the PID.\n");
    fflush(stdout);
    while (1) sleep(1);
    return 0;
}
