/*
 * Creating a Separate Process Group:
 *
 * - A child initially inherits its parent's PGID after fork().
 *
 * - setpgid(0, 0) changes the calling process's PGID
 *   to its own PID.
 *
 * - The child becomes the leader of a new process group.
 *
 * - Changing PGID does not change PID or PPID.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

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
        printf("\nChild Process:\n");

        printf("Before setpgid():\n");
        printf("PID  = %d\n", getpid());
        printf("PPID = %d\n", getppid());
        printf("PGID = %d\n", getpgrp());

        if (setpgid(0, 0) == -1)
        {
            perror("setpgid failed");
            exit(1);
        }

        printf("\nAfter setpgid():\n");
        printf("PID  = %d\n", getpid());
        printf("PPID = %d\n", getppid());
        printf("PGID = %d\n", getpgrp());
    }
    else
    {
        sleep(1); // Ensure the child process has time to change its process group before the parent prints its information.

        printf("\nParent Process:\n");
        printf("PID  = %d\n", getpid());
        printf("PPID = %d\n", getppid());
        printf("PGID = %d\n", getpgrp());
    }

    return 0;
}

/*
Output:
Child Process:
Before setpgid():
PID  = 8950
PPID = 8949
PGID = 8949

After setpgid():
PID  = 8950
PPID = 8949
PGID = 8950

Parent Process:
PID  = 8949
PPID = 606
PGID = 8949
kaviya_k@LAPTOP-BQC6TG5R:~/linux_ipc_in_c/linux_process_fundamentals/process_groups_and_sessions$ 
*/
