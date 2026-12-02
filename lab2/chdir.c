/* 17. chdir() - changes the working directory of THIS process only */
#include <stdio.h>
#include <unistd.h>
#include <limits.h>

int main(void)
{
    char path[PATH_MAX];

    getcwd(path, sizeof(path));
    printf("Before chdir: %s\n", path);             /* Task 3 */

    if (chdir("/usr") == -1) { perror("chdir"); return 1; }   /* Task 2: /tmp -> /usr */

    getcwd(path, sizeof(path));
    printf("After chdir:  %s\n", path);
    return 0;
}
