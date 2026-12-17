/*
 * Zombie Process:
 *
 * - A zombie is a child process that has terminated but whose
 *   parent has not collected its exit status.
 *
 * - The kernel retains the child's process-table entry until
 *   the parent calls wait() or waitpid().
 *
 * - wait(NULL) collects the termination status and reaps the child.
 *
 * - After successful reaping, the child is removed from the
 *   process table.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        return 1;
    }
    else if (pid == 0)
    {
        printf("Child: PID = %d\n", getpid());
        printf("Child: Terminating now.\n");
        exit(0);
    }
    else
    {
        printf("Parent: PID = %d\n", getpid());
        printf("Parent: Child PID = %d\n", pid);
        printf("Parent: Waiting for child...\n");
        // wait(NULL);  //if wait is added then child will be collected and the child will not become zombie process
        // printf("Parent: Child has been collected.\n");
        printf("Parent: Sleeping for 30 seconds...\n");

        sleep(30);

        printf("Parent: Completed.\n");
    }

    return 0;
}

/*
Output:
Parent: PID = 1657
Parent: Child PID = 1658
Parent: Not calling wait().
Parent: Sleeping for 30 seconds...
Child: PID = 1658
Child: Terminating now.
Parent: Completed.

kaviya_k@LAPTOP-BQC6TG5R:~$ ps -o pid,ppid,stat,cmd -p 1658
    PID    PPID STAT CMD
   1658    1657 Z+   [zombie_process] <defunct>


with wait(NULL);  //if wait is added then child will be collected and the child will not become zombie process
Output:
Parent: PID = 2592
Parent: Child PID = 2593
Parent: Waiting for child...
Child: PID = 2593
Child: Terminating now.
Parent: Child has been collected.
Parent: Sleeping for 30 seconds...
Parent: Completed.

kaviya_k@LAPTOP-BQC6TG5R:~$ ps -o pid,ppid,stat,cmd -p 2593
    PID    PPID STAT CMD
*/
