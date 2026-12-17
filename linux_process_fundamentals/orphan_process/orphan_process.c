/*
 * Orphan Process:
 *
 * - An orphan is a child process whose parent terminates
 *   while the child is still running.
 *
 * - Linux reparents the child to an appropriate reaper process.
 *
 * - getppid() returns the child's current parent PID.
 *
 * - An orphan is still an active process, not a zombie.

Important Linux process states
  State	    Meaning
    R	Running / Runnable
    S	Interruptible sleep
    D	Uninterruptible sleep (usually waiting for I/O)
    T	Stopped
    Z	Zombie
    I	Idle kernel thread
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
        printf("Child: PID = %d\n", getpid());
        printf("Child: Initial Parent PID = %d\n", getppid());

        printf("Child: Sleeping for 15 seconds...\n");
        sleep(15);

        printf("Child: New Parent PID = %d\n", getppid());
        printf("Child: Execution completed.\n");
    }
    else
    {
        printf("Parent: PID = %d\n", getpid());
        printf("Parent: Child PID = %d\n", pid);

        printf("Parent: Sleeping for 3 seconds...\n");
        sleep(3);

        printf("Parent: Terminating now.\n");
        exit(0);
    }

    return 0;
}

/*
Output:
kaviya_k@LAPTOP-BQC6TG5R:~/linux_ipc_in_c/linux_process_fundamentals/orphan_process$ ./orphan_process
Parent: PID = 5501
Parent: Child PID = 5502
Parent: Sleeping for 3 seconds...
Child: PID = 5502
Child: Initial Parent PID = 5501
Child: Sleeping for 15 seconds...
Parent: Terminating now.
kaviya_k@LAPTOP-BQC6TG5R:~/linux_ipc_in_c/linux_process_fundamentals/orphan_process$ Child: New Parent PID = 482
Child: Execution completed.

kaviya_k@LAPTOP-BQC6TG5R:~$ ps -o pid,ppid,stat,cmd -p 5502
    PID    PPID STAT CMD
   5502     482 S    ./orphan_process
kaviya_k@LAPTOP-BQC6TG5R:~$ 

*/
