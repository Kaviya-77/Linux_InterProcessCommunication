
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid;

    printf("Original Parent PID: %d\n", getpid());

    for (int i = 0; i < 3; i++)
    {
        pid = fork();

        if (pid < 0)
        {
            perror("Fork failed");
            return 1;
        }
        else if (pid == 0)
        {
            printf("Child %d: PID = %d, Parent PID = %d\n",
                   i + 1, getpid(), getppid());

            return 0;
        }
        else
        {
            printf("Parent: Created Child %d with PID = %d\n",
                   i + 1, pid);
        }
    }

    // Parent waits for all three children to finish.
    for (int i = 0; i < 3; i++)
    {
        wait(NULL);
    }

    printf("Parent: All children have completed.\n");

    return 0;
}
/*
 * CONCEPT: CREATING MULTIPLE CHILD PROCESSES USING fork()
 *
 * 1. Initially:
 *    - Only one parent process exists.
 *
 * 2. Creating multiple children:
 *    - Parent uses a for loop to call fork() three times.
 *    - Each successful fork() creates one child process.
 *    - Parent receives the child's PID (positive value).
 *    - Child receives 0 as the return value of fork().
 *
 * 3. Child process execution:
 *    - Each child prints its own PID using getpid().
 *    - Each child prints its parent's PID using getppid().
 *    - return 0 terminates the child from main().
 *    - This prevents the child from continuing the loop.
 *
 * 4. Parent process execution:
 *    - Only the original parent continues the loop.
 *    - It creates three children one after another.
 *    - Each child has the original parent's PID as its PPID.
 *
 * 5. wait(NULL):
 *    - Parent waits for one child to terminate.
 *    - Calling wait() three times collects all three children.
 *    - Prevents the parent from finishing before the children.
 *    - Collects child termination status and prevents zombies.
 *
 * 6. Final result:
 *    - 1 original parent process.
 *    - 3 child processes.
 *    - Total = 4 processes.
 *
 * 7. Important points:
 *    - Every successful fork() creates a new process.
 *    - Child processes also continue after fork().
 *    - Use return or exit to prevent unwanted child creation.
 *    - Process execution order is not guaranteed.
 */