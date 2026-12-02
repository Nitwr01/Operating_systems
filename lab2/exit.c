/* 4. exit() - stops the process and returns a status
 * Run:  ./exit ; echo $?      -> prints 3
 */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    printf("Program starts.\n");
    exit(3);                            /* Task 2: exit(7) -> exit(3) */
    printf("This line will not run.\n");
    return 0;                           /* Task 4: 'return 3' from main gives the same $? */
}
