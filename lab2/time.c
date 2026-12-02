/* 20. time() - seconds since the Unix epoch; measure a simple operation */
#include <stdio.h>
#include <time.h>
#include <unistd.h>

int main(void)
{
    time_t start = time(NULL);
    printf("Current epoch time: %ld\n", (long)start);

    /* Task 3-4: two time() values and their difference */
    volatile unsigned long sum = 0;
    for (unsigned long i = 0; i < 300000000UL; i++) sum += i;
    sleep(2);

    time_t end = time(NULL);
    printf("End epoch time:     %ld\n", (long)end);
    printf("Operation took about %ld seconds\n", (long)(end - start));
    return 0;
}
