
/*
===========================================================
          PRACTICAL 08: WAITPID() SYSTEM CALL
===========================================================

1. WHAT IS waitpid()?

   - waitpid() is a system call used by a parent process
     to wait for a specific child or a group of children.
   - It collects the child's termination information.
   - It helps prevent zombie processes.

2. SYNTAX:

   pid_t waitpid(pid_t pid, int *status, int options);

   Header files:
   #include <sys/types.h>
   #include <sys/wait.h>
   #include <unistd.h>

3. PARAMETERS:

   A) pid - Specifies which child to wait for.

      pid > 0  : Wait for the child with that specific PID.
      pid == 0 : Wait for any child in the same process group.
      pid == -1: Wait for any child (similar to wait()).
      pid < -1 : Wait for any child in the process group
                 whose ID is abs(pid).

   B) status - Receives the child's termination information.

      NULL       : Discard the termination status.
      &status    : Pass the address of an integer variable.
                   Kernel writes the encoded status into it.

      Useful status macros:

      WIFEXITED(status)    : Checks normal termination.
      WEXITSTATUS(status)  : Gets the child's exit code.
      WIFSIGNALED(status)  : Checks termination due to a signal.
      WTERMSIG(status)     : Gets the terminating signal number.
      WIFSTOPPED(status)   : Checks whether child was stopped.
      WSTOPSIG(status)     : Gets the signal that stopped it.
      WIFCONTINUED(status) : Checks whether child resumed.

      NOTE: Check WIFEXITED() before using WEXITSTATUS().

   C) options - Specifies how the parent should wait.

      0          : Normal blocking wait.
      WNOHANG    : Non-blocking wait.
      WUNTRACED  : Also report stopped children.
      WCONTINUED : Also report resumed children.

4. RETURN VALUES:

      Positive PID : PID of the child whose state change
                     was reported/collected.
      0            : With WNOHANG, no state change is
                     currently available.
      -1           : Error occurred.

   Common errors:

      ECHILD : No eligible child process exists.
      EINTR  : waitpid() was interrupted by a signal.
      EINVAL : Invalid options specified.

   NOTE: Normal successful blocking wait returns the
         child's PID, NOT zero.

5. DIFFERENCE BETWEEN wait() AND waitpid():

      wait()    : Waits for any one child.
      waitpid() : Can wait for a specific child or group.

      wait() is blocking by default.
      waitpid() supports blocking and non-blocking modes.

      wait(NULL) is equivalent to:
      waitpid(-1, NULL, 0);

6. IMPORTANT EXECUTION SCENARIOS:

   Scenario 1:
      - Child 1 is running.
      - Parent calls waitpid(pid1, NULL, 0).
      - Parent blocks until Child 1 terminates.

   Scenario 2:
      - Child 1 is running.
      - Child 2 has terminated.
      - Parent calls waitpid(pid1, NULL, 0).
      - Parent waits specifically for Child 1.
      - Child 2 remains a zombie until collected.
      - Later, waitpid(pid2, NULL, 0) collects Child 2.

   Scenario 3:
      - No eligible child exists.
      - waitpid() returns -1.
      - errno is set to ECHILD.
      - It does not block.

7. ZOMBIE PROCESS:

   - A zombie is a child that has terminated but whose
     termination status has not yet been collected.
   - It is not actively executing.
   - Linux retains its process-table entry temporarily.
   - Parent calls wait() or waitpid() to collect it.
   - After collection, the zombie entry disappears.

   We verified the zombie using:

   ps -o pid,ppid,stat,cmd -p <child_pid>

   Example output:

   PID    PPID    STAT    CMD
   10389  10387   Z+      [waitpid_specifi] <defunct>

      Z : Zombie state.
      + : Foreground process group.
      <defunct> : Process has terminated.

8. PRACTICAL OBSERVATIONS:

   - waitpid() waits for the child selected by its PID.
   - Child processes execute independently.
   - Process scheduling order is not guaranteed.
   - sleep() was used to observe execution and zombie
     states; it is not required for waitpid().
   - A terminated child remains a zombie until collected.
   - Each child must be collected separately to reap all
     children.

9. QUICK REVISION:

      wait()                  -> Any one child.
      waitpid(pid, ...)       -> Specific child.
      waitpid(-1, ...)        -> Any child.
      waitpid(pid, NULL, 0)   -> Blocking wait.
      WNOHANG                 -> Non-blocking check.
      Positive return         -> Child PID.
      Zero return             -> No state change with WNOHANG.
      -1 return                -> Error.
      Zombie                  -> Terminated, not yet collected.
      wait()/waitpid()        -> Collects child status and
                                 reaps the child.

===========================================================
              END OF PRACTICAL 08 THEORY
===========================================================
*/


#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid1,pid2;

    pid1=fork();

    if (pid1 < 0)
    {
        perror("First fork failed");
        return 1;
    }


    else if(pid1==0)
    {
         printf("Child 1: PID = %d\n", getpid());

        sleep(5);

        printf("Child 1: Execution completed.\n");

        return 0;

    }

    pid2=fork();

    if (pid2 < 0)
    {
        perror("Second fork failed");
        return 1;
    }
    else if(pid2==0)
    {
         printf("Child 2: PID = %d\n", getpid());

        sleep(2);

        printf("Child 2: Execution completed.\n");

        return 0;

    }

    // Parent process
    printf("Parent: PID = %d\n", getpid());

    printf("Parent: Child 1 PID = %d\n", pid1);
    printf("Parent: Child 2 PID = %d\n", pid2);

    printf("Parent: Waiting specifically for Child 1...\n");

    pid_t result = waitpid(pid1, NULL, 0);
    printf("Parent: Waiting 5 seconds before collecting Child 2...\n");
    sleep(5);

    if (result == -1)
    {
        perror("waitpid failed");
        return 1;
    }

    printf("Parent: waitpid() returned PID = %d\n", result);

    printf("Parent: Child 1 has been collected.\n");

    printf("Parent: Waiting 15 seconds before collecting Child 2...\n");

    sleep(15);



    // Collect the remaining child
    waitpid(pid2, NULL, 0);

    printf("Parent: Both children have been collected.\n");

    return 0;

}

/*
Output:
kaviya_k@LAPTOP-BQC6TG5R:~/linux_ipc_in_c/linux_process_fundamentals/waitpid_specific_child$ ./waitpid_specific_child
Parent: PID = 10387
Parent: Child 1 PID = 10388
Parent: Child 2 PID = 10389
Parent: Waiting specifically for Child 1...
Child 1: PID = 10388
Child 2: PID = 10389
Child 2: Execution completed.
Child 1: Execution completed.
Parent: Waiting 5 seconds before collecting Child 2...
Parent: waitpid() returned PID = 10388
Parent: Child 1 has been collected.
Parent: Waiting 15 seconds before collecting Child 2...
Parent: Both children have been collected.

checking child2's zombie state using ps command:
kaviya_k@LAPTOP-BQC6TG5R:~$ ps -o pid,ppid,stat,cmd -p 10389
    PID    PPID STAT CMD
  10389   10387 Z+   [waitpid_specifi] <defunct>

*/