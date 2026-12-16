#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void)
{
    printf("Before fork: PID = %d\n", getpid());

    fork();
    fork();
    fork();

    printf("After fork: PID = %d, PPID = %d\n",
           getpid(), getppid());
    
    return 0;
}

/*
 * PRACTICAL 06: MULTIPLE fork() CALLS
 *
 * 1. fork() SYSTEM CALL:
 *    - fork() creates a new child process.
 *    - Parent and child continue execution from the
 *      statement immediately after fork().
 *    - Every process that reaches a fork() executes it.
 *
 * 2. MULTIPLE CONSECUTIVE fork() CALLS:
 *    - Initially, only one process (original parent) exists.
 *    - First fork(): 1 process creates 1 child = 2 processes.
 *    - Second fork(): Both existing processes create children
 *      = 4 processes.
 *    - Third fork(): All 4 existing processes create children
 *      = 8 processes.
 *
 * 3. PROCESS COUNT FORMULA:
 *    - Total processes = 2^n
 *    - n = Number of consecutive fork() calls.
 *    - Number of child processes = 2^n - 1.
 *    - The formula assumes all processes successfully execute
 *      every fork() call.
 *
 *    Example:
 *    1 fork()  = 2 processes
 *    2 forks() = 4 processes
 *    3 forks() = 8 processes
 *    4 forks() = 16 processes
 *
 * 4. fork() RETURN VALUES:
 *    - Parent receives the child's PID (positive value).
 *    - Child receives 0.
 *    - On failure, fork() returns -1 to the calling process.
 *    - Every process gets its own fork() return value.
 *
 * 5. fork() INSIDE AN if CONDITION:
 *    - if (fork() == 0):
 *    - Child receives 0, so the if block executes.
 *    - Parent receives a positive PID, so the else block
 *      executes.
 *    - Each process evaluates the condition independently.
 *
 * 6. PROCESS EXECUTION ORDER:
 *    - Linux scheduler decides which process executes first.
 *    - Parent may execute before child or vice versa.
 *    - Execution order is not guaranteed.
 *    - Output order may change between executions.
 *
 * 7. PID AND PPID:
 *    - getpid() returns the current process ID.
 *    - getppid() returns the current parent process ID.
 *    - Every process has its own PID.
 *
 * 8. ORPHAN PROCESS:
 *    - If a parent terminates before its child, the child
 *      becomes an orphan process.
 *    - Linux reparents the orphan to an appropriate
 *      system reaper process.
 *    - Therefore, getppid() may return a different PID
 *      if the original parent has already terminated.
 *
 * 9. IMPORTANT OBSERVATIONS:
 *    - Three consecutive fork() calls create 8 processes.
 *    - Statements before fork() execute only in the
 *      original process.
 *    - Statements after all fork() calls can execute
 *      in all 8 processes.
 *    - Use wait() to make the parent wait for child
 *      termination and collect child status.
 *
 */
 /*
 output Example:
 Before fork: PID = 2521
After fork: PID = 2521, PPID = 745
After fork: PID = 2525, PPID = 2521
After fork: PID = 2522, PPID = 2521
After fork: PID = 2523, PPID = 2521
After fork: PID = 2526, PPID = 2522
After fork: PID = 2527, PPID = 2523
After fork: PID = 2524, PPID = 2522
After fork: PID = 2528, PPID = 485
 */

