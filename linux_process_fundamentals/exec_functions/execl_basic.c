/*
 * execl():
 *
 * - Replaces the current process program with a new program.
 * - Does not create a new process.
 * - The PID remains unchanged.
 * - On success, execl() does not return.
 * - On failure, it returns -1.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    printf("Before execl():\n");
    printf("PID = %d\n", getpid());

    printf("\nExecuting ls command using execl()...\n");

    execl("/bin/ls", "ls", "-l", NULL);

    printf("After execl(): PID = %d\n", getpid());

    // This executes only if execl() fails.
    perror("execl failed");

    return 1;
}
/*
Output:
Before execl():
PID = 11275

Executing ls command using execl()...
total 20
-rwxr-xr-x 1 kaviya_k kaviya_k 16128 Dec 17 15:10 execl_basic
-rw-r--r-- 1 kaviya_k kaviya_k   389 Dec 17 15:10 execl_basic.c
*/
