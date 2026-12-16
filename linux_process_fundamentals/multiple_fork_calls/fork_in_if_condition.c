#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void)
{
    fork();

    if (fork() == 0)
    {
        printf("Child process: PID = %d, PPID = %d\n",
               getpid(), getppid());
    }
    else
    {
        printf("Parent process: PID = %d, PPID = %d\n",
               getpid(), getppid());
    }

    return 0;
}
/*
 * fork() inside an if condition:
 *
 * - Both existing processes execute the second fork().
 * - Parent receives a positive PID and executes else.
 * - Child receives 0 and executes if.
 * - Each process evaluates the condition independently.
 * - Total processes = 4.
 */
 
/*output Example:
Parent process: PID = 3833, PPID = 745
Parent process: PID = 3834, PPID = 3833
Child process: PID = 3835, PPID = 485
Child process: PID = 3836, PPID = 485
*/