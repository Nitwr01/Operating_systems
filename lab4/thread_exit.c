#include <stdio.h>
#include <pthread.h>

void *worker(void *arg)
{
    printf("Worker is finishing.\n");
    pthread_exit((void *)"Completed");
}

int main(void)
{
    pthread_t thread;
    void *result = NULL;

    pthread_create(&thread, NULL, worker, NULL);
    pthread_join(thread, &result);
    printf("Worker result: %s\n", (char *)result);
    return 0;
}
