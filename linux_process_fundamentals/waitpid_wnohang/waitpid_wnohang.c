
/*
===========================================================
       PRACTICAL 09: NON-BLOCKING WAIT USING WNOHANG
===========================================================

1. WHAT IS WNOHANG?

   - WNOHANG is an option used with waitpid().
   - It makes waitpid() non-blocking.
   - Parent does not wait if the child is still running.
   - Parent can continue performing other tasks.

2. SYNTAX:

   waitpid(pid, &status, WNOHANG);

   - pid    : Specifies which child to monitor.
   - status : Stores the child's termination information.
   - WNOHANG: Requests non-blocking behaviour.

3. RETURN VALUES:

   > 0 : Returns the PID of the child whose state change
         was reported. For a terminated child, it is
         collected (reaped).

   == 0: No reportable state change is currently available.
         Parent continues execution without blocking.

   == -1: Error occurred.

   Common errors:
   ECHILD : No eligible child exists.
   EINTR  : System call was interrupted by a signal.
   EINVAL : Invalid options specified.

4. EXECUTION FLOW:

   Step 1:
      - Parent creates a child using fork().
      - Parent receives the child's PID.
      - Child receives 0.

   Step 2:
      - Child sleeps for 5 seconds.
      - Parent calls waitpid(pid, &status, WNOHANG).

   Step 3:
      - Child is still running.
      - waitpid() returns 0.
      - Parent does not block.

   Step 4:
      - Parent checks the child's status repeatedly.
      - sleep(1) pauses the parent for one second.
      - Child continues executing independently.

   Step 5:
      - Child completes execution and terminates.
      - waitpid() returns the child's PID.
      - Parent collects the child's termination status.

   Step 6:
      - WIFEXITED(status) checks normal termination.
      - WEXITSTATUS(status) retrieves the exit code.
      - Exit code 0 indicates successful normal termination.

5. IMPORTANT DIFFERENCE:

   waitpid(pid, &status, 0)
      - Blocking wait.
      - Parent waits until the selected child changes state.

   waitpid(pid, &status, WNOHANG)
      - Non-blocking wait.
      - Returns immediately if no reportable state change
        is available.

6. WHY DID WE USE sleep(1)?

   - sleep(1) pauses the parent for one second.
   - It avoids continuously checking the child in a
     tight loop (busy waiting).
   - It is not required by WNOHANG.
   - Without sleep(), the parent can repeatedly check
     the child's status or perform other work.

7. IMPORTANT OBSERVATIONS:

   - WNOHANG does not terminate the child.
   - WNOHANG does not make the parent sleep.
   - Parent and child execute independently.
   - Parent can perform other tasks while the child runs.
   - When the child terminates, the parent can collect it.
   - If a child terminates before the parent checks it,
     waitpid() can collect it immediately.

8. QUICK REVISION:

   waitpid() with 0       -> Blocking wait.
   waitpid() with WNOHANG -> Non-blocking wait.
   Return 0               -> No state change available.
   Positive return        -> Child PID.
   Return -1              -> Error.
   sleep(1)               -> Voluntary parent pause.
   WIFEXITED()            -> Checks normal termination.
   WEXITSTATUS()          -> Retrieves exit code.

===========================================================
             END OF WNOHANG PRACTICAL
===========================================================
*/

#include <stdio.h>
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

        sleep(5);

        printf("Child: Execution completed.\n");

        return 0;
    }
    else
    {
        int status;
        pid_t result;

        printf("Parent: PID = %d\n", getpid());

        printf("Parent: Checking child status...\n");

        do
        {
            result = waitpid(pid, &status, WNOHANG);

            if (result == 0)
            {
                printf("Parent: Child is still running.\n");
                sleep(1);
            }
            else if (result == pid)
            {
                printf("Parent: Child has terminated.\n");

                if (WIFEXITED(status))
                {
                    printf("Parent: Child exit status = %d\n",
                           WEXITSTATUS(status));
                }
            }
            else
            {
                perror("waitpid failed");
                return 1;
            }

        } while (result == 0);
    }

    return 0;
}

/*
Output Example:
kaviya_k@LAPTOP-BQC6TG5R:~/linux_ipc_in_c/linux_process_fundamentals/waitpid_wnohang$ ./waitpid_wnohang
Parent: PID = 13217
Parent: Checking child status...
Parent: Child is still running.
Child: PID = 13218
Parent: Child is still running.
Parent: Child is still running.
Parent: Child is still running.
Parent: Child is still running.
Child: Execution completed.
Parent: Child has terminated.
Parent: Child exit status = 0
*/
