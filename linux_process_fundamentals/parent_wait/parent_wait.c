
/*
===============================================================================
PRACTICAL 07: PARENT-CHILD SYNCHRONIZATION USING wait()
===============================================================================

OBJECTIVE:
---------
To understand how a parent process waits for its child process to terminate
using the wait() system call.

To understand:
1. wait() function declaration and header file.
2. How parent and child processes execute after fork().
3. How wait() blocks the parent process.
4. How wait() behaves when the child finishes before the parent calls wait().
5. How wait() collects and reaps a terminated child process.
6. How to retrieve the child's termination status.
7. How the Linux kernel provides termination information to the parent.
8. Return values and error handling of wait().


1. HEADER FILES:
----------------
#include <stdio.h>       -> printf(), perror()
#include <unistd.h>      -> fork(), getpid()
#include <sys/types.h>  -> pid_t
#include <sys/wait.h>   -> wait(), status macros
#include <errno.h>       -> errno, EINTR, ECHILD


2. FUNCTION DECLARATION:
------------------------
    pid_t wait(int *status);

Return type:
    pid_t

Parameter:
    int *status

The status parameter is a pointer to an integer variable.

The parent process creates this variable and passes its address to wait().

The Linux kernel writes the child's encoded termination information into
this memory location when wait() successfully collects the child.

Passing NULL means the parent does not want to retrieve the termination
status, but the child is still collected and reaped.


3. HOW fork() WORKS:
--------------------
fork() creates a new child process.

After a successful fork():

    Parent process -> fork() returns the child's PID (positive integer).
    Child process  -> fork() returns 0.

Both parent and child continue executing from the instruction immediately
after fork().

The scheduler decides which process executes first.

The execution order is NOT guaranteed.


4. WHY DO WE NEED wait()?
--------------------------
After fork(), parent and child execute independently.

Sometimes the parent needs to ensure that the child has completed before
continuing with its next operation.

wait() provides synchronization between parent and child.

It allows the parent to wait for the termination of any one of its child
processes.

By default, wait() blocks the parent if no child has terminated yet.


5. HOW wait() WORKS INTERNALLY:
-------------------------------
CASE 1: CHILD IS STILL RUNNING

    1. Parent calls wait().
    2. Kernel checks the child process state.
    3. Child has not terminated.
    4. Parent is blocked (waiting).
    5. Child continues executing independently.
    6. Child eventually terminates.
    7. Kernel wakes up the parent.
    8. wait() returns the child's PID.

CASE 2: CHILD HAS ALREADY TERMINATED

    1. Child finishes execution before parent calls wait().
    2. Kernel retains the child's termination information.
    3. The terminated but unreaped child is called a ZOMBIE.
    4. Parent eventually calls wait().
    5. Kernel immediately collects the child's termination information.
    6. The child is reaped and its zombie entry is removed.
    7. wait() returns the child's PID.

IMPORTANT:
wait() does not wait for a terminated child to execute again.
It immediately collects an already-terminated child if it is still
eligible to be collected.


6. ZOMBIE PROCESS:
------------------
A zombie is a child process that has terminated but has not yet been
collected by its parent.

The kernel retains a small amount of termination information, including
the child's PID and exit status.

The process is no longer executing, but its process-table entry remains
until it is reaped.

wait() collects the terminated child and prevents that zombie entry from
remaining.

IMPORTANT:
A zombie is not an actively executing process.


7. wait() RETURN VALUES:
------------------------
The function returns pid_t.

CASE 1: SUCCESS
    Returns the positive PID of the child that was collected.

CASE 2: NO ELIGIBLE CHILD
    Returns -1.
    errno = ECHILD.

    This happens when the calling process has no eligible child to wait for.

CASE 3: INTERRUPTED BY A SIGNAL
    Returns -1.
    errno = EINTR.

    This can happen if a signal interrupts wait() before a child is collected.

IMPORTANT:
    Positive PID -> Successful collection.
    -1           -> Error.
    0            -> Not a successful return value for wait().


8. STATUS PARAMETER:
--------------------
Example:

    int status;
    pid_t child_pid = wait(&status);

The parent creates the integer variable status.

The parent passes &status (the memory address) to wait().

The Linux kernel writes the encoded termination information into that
memory location.

The parent then interprets the status using special macros.

The parent does NOT already know the child's termination status.


9. IMPORTANT STATUS MACROS:
----------------------------

WIFEXITED(status):
    Checks whether the child terminated normally.

WEXITSTATUS(status):
    Retrieves the child's exit code if WIFEXITED(status) is true.

WIFSIGNALED(status):
    Checks whether the child terminated because of a signal.

WTERMSIG(status):
    Retrieves the signal number that terminated the child.

WIFSTOPPED(status):
    Checks whether the child was stopped by a signal.

WSTOPSIG(status):
    Retrieves the signal number that stopped the child.

WIFCONTINUED(status):
    Checks whether a stopped child has resumed execution.

IMPORTANT:
    Always check WIFEXITED(status) before using WEXITSTATUS(status).

    The status integer is encoded termination information.
    Do not assume it directly contains the child's exit code.


10. NULL VS &status:
--------------------

    wait(NULL);

    - Parent waits for a child to terminate.
    - Child is collected and reaped.
    - Parent does not retrieve the child's termination status.

    wait(&status);

    - Parent waits for a child to terminate.
    - Child is collected and reaped.
    - Kernel writes the encoded termination information into status.
    - Parent can inspect the termination information.


11. WHO WRITES THE STATUS?
---------------------------
    Parent process:
        Creates the status variable and passes its address.

    Child process:
        Terminates with an exit code or due to a signal.

    Linux kernel:
        Collects the child's termination information and writes the
        encoded status into the parent's supplied memory location.

    Parent process:
        Reads the status using WIFEXITED(), WEXITSTATUS(), etc.

IMPORTANT:
    The child does NOT directly write to the parent's status variable.


12. ERROR HANDLING:
-------------------
Always check whether wait() returns -1.

    if (child_pid == -1)
    {
        perror("wait failed");
    }

Common errors:

    ECHILD:
        No eligible child process exists.

    EINTR:
        wait() was interrupted by a signal.

If wait() is interrupted by a signal, the parent may need to call wait()
again, depending on the application.


13. IMPORTANT DIFFERENCE:
--------------------------

wait():
    Waits for any one child process.
    Blocks by default if no child has terminated.
    No non-blocking option.

waitpid():
    Can wait for a specific child process.
    Supports non-blocking operation using WNOHANG.
    We will study this in Practical 08.


14. KEY TAKEAWAYS:
------------------
1. fork() creates a child process.
2. Parent receives the child's PID from fork().
3. Child receives 0 from fork().
4. Parent and child execute independently.
5. wait() synchronizes the parent with child termination.
6. wait() blocks if no child has terminated.
7. If a child has already terminated, wait() collects it immediately.
8. wait() returns the PID of the collected child on success.
9. wait() returns -1 on error.
10. wait(NULL) discards the termination status, not the collection.
11. wait(&status) allows the parent to inspect termination information.
12. The kernel writes the encoded termination information.
13. wait() reaps a terminated child and removes its zombie entry.
14. Each successful wait() collects one child.


===============================================================================
PROGRAM EXECUTION
===============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

int main(void)
{
    // Create an integer variable to store the child's termination status.
    int status;

    // Create a child process.
    pid_t pid = fork();

    if (pid < 0)
    {
        // fork() failed. No child process was created.
        perror("Fork failed");
        return 1;
    }
    else if (pid == 0)
    {
        // Child process.
        printf("Child: PID = %d\n", getpid());

        printf("Child: Execution completed.\n");

        // Child terminates normally with exit code 5.
        return 5;
    }
    else
    {
        // Parent process.
        printf("Parent: PID = %d\n", getpid());

        printf("Parent: Created child with PID = %d\n", pid);

        printf("Parent: Waiting for child to finish...\n");

        // Parent waits for any one child to terminate.
        // &status passes the address of the parent's status variable.
        // The kernel writes the child's encoded termination information
        // into this memory location.
        pid_t child_pid = wait(&status);

        // Check whether wait() failed.
        if (child_pid == -1)
        {
            perror("wait failed");

            // Handle an interrupted wait.
            if (errno == EINTR)
            {
                printf("wait() was interrupted by a signal.\n");
            }

            return 1;
        }

        // wait() returns the PID of the child it collected.
        printf("Parent: wait() returned PID = %d\n", child_pid);

        // Check whether the child terminated normally.
        if (WIFEXITED(status))
        {
            printf("Parent: Child exited normally.\n");

            // Extract the child's actual exit code.
            printf("Parent: Child exit status = %d\n",
                   WEXITSTATUS(status));
        }
        else if (WIFSIGNALED(status))
        {
            // Child terminated because of a signal.
            printf("Parent: Child terminated by signal = %d\n",
                   WTERMSIG(status));
        }

        printf("Parent: Child has been collected.\n");

        printf("Parent: Execution completed.\n");
    }

    return 0;
}

/*
Output Example:
Parent: PID = 11550
Parent: Created child with PID = 11551
Parent: Waiting for child to finish...
Child: PID = 11551
Child: Execution completed.
Parent: wait() returned PID = 11551
Parent: Child exited normally.
Parent: Child exit status = 5
Parent: Child has been collected.
Parent: Execution completed.
*/
