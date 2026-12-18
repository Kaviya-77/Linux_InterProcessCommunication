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

/*
 * EXEC() FAMILY – VARIANTS
 *
 * The exec() family replaces the current process image with a new program.
 * It does not create a new process. The PID remains unchanged.
 *
 * Six variants:
 *
 * 1. execl()
 *    - 'l' means list.
 *    - Arguments are passed individually.
 *    - Requires the executable's path.
 *
 * 2. execv()
 *    - 'v' means vector (array).
 *    - Arguments are passed using an array of strings.
 *    - Requires the executable's path.
 *
 * 3. execlp()
 *    - 'l' means list.
 *    - 'p' means search using the PATH environment variable.
 *    - Arguments are passed individually.
 *
 * 4. execvp()
 *    - 'v' means vector (array).
 *    - 'p' means search using the PATH environment variable.
 *    - Arguments are passed using an array.
 *
 * 5. execle()
 *    - 'l' means list.
 *    - 'e' means custom environment.
 *    - Arguments are passed individually.
 *    - Allows the caller to provide a custom environment array.
 *
 * 6. execve()
 *    - 'v' means vector (array).
 *    - 'e' means custom environment.
 *    - Arguments are passed using an array.
 *    - Allows the caller to provide a custom environment array.
 *
 * IMPORTANT POINTS:
 *
 * - Successful exec() calls do not return.
 * - If exec() fails, it returns -1 and sets errno.
 * - The PID remains unchanged after successful execution.
 * - The old program's code, data, heap and stack are replaced.
 * - Open file descriptors remain open unless marked close-on-exec
 *   (FD_CLOEXEC).
 * - execve() is the underlying system-call interface used by the
 *   other exec() library functions on Linux.
 *
 * REMEMBER:
 * l = List of arguments
 * v = Vector (array) of arguments
 * p = Search executable using PATH
 * e = Custom environment
 */