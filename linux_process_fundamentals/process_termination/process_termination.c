
/*
===========================================================
       PRACTICAL 10: PROCESS TERMINATION USING exit()
===========================================================

1. WHAT IS exit()?

   - exit() is a C standard library function.
   - It terminates the calling process normally.
   - It accepts an integer exit status.
   - The exit status can be collected by the parent.

2. SYNTAX:

   #include <stdlib.h>

   exit(status);

   Examples:

   exit(0) : Successful termination.
   exit(1) : Termination commonly indicating an error.
   exit(5) : Normal termination with exit status 5.

3. WHAT HAPPENS WHEN exit() IS CALLED?

   - Registered atexit() functions are executed.
   - Buffered standard I/O streams are flushed and closed.
   - The process terminates.
   - Its termination status becomes available to the parent.

4. EXECUTION FLOW:

   Step 1:
      - Parent creates a child using fork().
      - Parent receives the child's PID.
      - Child receives 0.

   Step 2:
      - Child prints a message.
      - Child calls exit(5).
      - Child terminates normally.
      - Statements after exit(5) are not executed.

   Step 3:
      - Parent calls wait(&status).
      - Parent waits for the child to terminate.
      - Kernel provides the termination information.
      - Parent collects the child.

   Step 4:
      - WIFEXITED(status) checks normal termination.
      - WEXITSTATUS(status) retrieves the exit code.
      - Output is 5 because the child called exit(5).

5. IMPORTANT POINTS:

   - exit() terminates only the calling process.
   - exit(5) is still normal termination.
   - Exit status is different from a signal number.
   - The parent can retrieve the exit status using wait()
     or waitpid().
   - Exit status available through WEXITSTATUS() is
     limited to the low-order 8 bits.

6. QUICK REVISION:

   exit(0)          -> Normal termination, status 0.
   exit(5)          -> Normal termination, status 5.
   exit(1)          -> Normal termination, status 1.
   WIFEXITED()      -> Checks normal termination.
   WEXITSTATUS()    -> Retrieves the exit status.
   wait(&status)    -> Collects child termination status.

===========================================================
             END OF PRACTICAL 10 THEORY
===========================================================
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

        printf("Child: Terminating with exit status 5.\n");

        exit(5);
    }
    else
    {
        int status;

        printf("Parent: PID = %d\n", getpid());

        wait(&status);

        if (WIFEXITED(status))
        {
            printf("Parent: Child terminated normally.\n");

            printf("Parent: Child exit status = %d\n",
                   WEXITSTATUS(status));
        }
    }

    return 0;
}

/*
Output:
kaviya_k@LAPTOP-BQC6TG5R:~/linux_ipc_in_c/linux_process_fundamentals/process_termination$ ./process_termination
Parent: PID = 15242
Child: PID = 15243
Child: Terminating with exit status 5.
Parent: Child terminated normally.
Parent: Child exit status = 5
*/
