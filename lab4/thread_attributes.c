#include <stdio.h>
#include <pthread.h>

void *worker(void *arg)
{
    printf("Thread created with an attribute object.\n");
    return NULL;
}

int main(void)
{
    pthread_t thread;
    pthread_attr_t attr;

    if (pthread_attr_init(&attr) != 0) {
        printf("Attribute initialization failed.\n");
        return 1;
    }

    if (pthread_create(&thread, &attr, worker, NULL) != 0) {
        printf("Thread creation failed.\n");
        pthread_attr_destroy(&attr);
        return 1;
    }

    pthread_attr_destroy(&attr);
    pthread_join(thread, NULL);
    return 0;
}
