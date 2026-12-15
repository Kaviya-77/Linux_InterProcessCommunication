/*convert C source code into an executable

gcc -Wall -Wextra -g fork_basic.c -o fork_basic

 gcc	         GNU Compiler Collection – compiles C code.
-Wall	         Enables commonly useful warnings.
-Wextra	         Enables additional warnings.
-g	             Adds debugging information for GDB.
fork_basic.c	 Input C source file.
-o fork_basic	 Names the output executable fork_basic.*/


/*
===============================================================================
                 LINUX PROCESS FUNDAMENTALS - PRACTICAL 01
                         PROCESS CREATION USING fork()
===============================================================================

1. WHAT IS A PROCESS?
---------------------
A process is a program that is currently being executed.

For example:
    ./fork_basic

When we execute this command, the Linux operating system creates a process
to execute our compiled program.

Every process has its own unique Process ID (PID).

Linux assigns this PID when the process is created.

2. HOW DOES LINUX START THIS PROGRAM?
--------------------------------------
Step 1: We write the C program in fork_basic.c.

Step 2: We compile it using:

        gcc -Wall -Wextra -g fork_basic.c -o fork_basic

Step 3: GCC generates an executable file named fork_basic.

Step 4: We execute it using:

        ./fork_basic

Step 5: Linux creates a process and assigns it a PID.

Step 6: The process starts executing main().

At this point, only ONE process exists for our program.

3. WHAT IS fork()?
------------------
fork() is a system call used to create a new process.

The process that calls fork() is called the PARENT PROCESS.

The newly created process is called the CHILD PROCESS.

When fork() executes successfully:

    - Linux creates a child process.
    - The child gets a new, unique PID.
    - Both parent and child continue execution from the
      instruction immediately after fork().

IMPORTANT:
    fork() does NOT execute the program from the beginning again.
    Both processes continue from the point where fork() returns.

4. WHAT HAPPENS TO MEMORY WHEN fork() IS CALLED?
------------------------------------------------
Before fork():

    Only one process exists.

    Parent Process (PID = 1000)

    Memory:
        pid variable
        Program instructions
        Stack
        Heap
        Other process resources

After fork():

    Two processes exist.

    Parent Process (PID = 1000)
    Child Process  (PID = 1001)

    Both processes have separate virtual address spaces.

    Initially, the child receives a logical copy of the parent's
    memory and execution context.

    IMPORTANT - COPY-ON-WRITE (COW):

    Linux does not immediately copy every physical memory page.

    Instead, parent and child initially share physical memory pages
    where possible.

    When either process modifies a shared page, Linux creates a
    separate physical copy for that process.

    Therefore:
        - Parent's variable changes do not affect child's variable.
        - Child's variable changes do not affect parent's variable.

    Each process behaves as if it has its own independent memory.

5. WHAT DOES fork() RETURN?
----------------------------
fork() returns DIFFERENT VALUES in the two processes.

    Situation                         Return value

    Parent - successful creation      Child's PID (positive number)
    Child  - successful creation      0
    Parent - creation failure         -1

    On failure:
        - No child process is created.
        - Parent receives -1.
        - errno is set to indicate the reason for failure.

IMPORTANT:
    fork() does not return two values into one variable.

    After fork(), there are two processes, each with its own
    execution context and its own logical copy of the pid variable.

    Parent's pid variable = Child's PID
    Child's pid variable  = 0

6. IMPORTANT PROCESS IDENTIFICATION FUNCTIONS
-----------------------------------------------

    getpid()
        Returns the PID of the currently executing process.

    getppid()
        Returns the PID of the parent of the currently executing process.

    pid
        Stores the return value received from fork().
        It is NOT necessarily the PID of the current process.

7. PROGRAM EXECUTION FLOW
--------------------------

BEFORE fork():

    One process exists.

          Process
          PID = 1000
              |
              |
           fork()
              |
              V

AFTER SUCCESSFUL fork():

             fork()
                |
          +-----+-----+
          |           |
          V           V
        Parent       Child
        PID=1000     PID=1001
          |           |
      pid = 1001    pid = 0
          |           |
      pid > 0?      pid == 0?
          |           |
          V           V
      Parent code   Child code

Both processes execute independently.

The operating system scheduler decides which process gets CPU time
first. Therefore, the order of their printf() output is NOT guaranteed.

8. TWO POSSIBLE OUTPUT ORDERS
------------------------------

Example PIDs:
    Parent PID = 1000
    Child PID  = 1001

SCENARIO 1: Parent executes printf() first

    This is the parent process. PID: 1000, Child PID: 1001
    This is the child process. PID: 1001, Parent PID: 1000

SCENARIO 2: Child executes printf() first

    This is the child process. PID: 1001, Parent PID: 1000
    This is the parent process. PID: 1000, Child PID: 1001

Both outputs are correct.

The actual PIDs will differ each time the program runs.

===============================================================================
                         ACTUAL C PROGRAM
===============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void)
{
    /*
     * fork() requests Linux to create a child process.
     *
     * After successful creation:
     *
     * Parent process:
     *     pid receives the child's PID (positive number).
     *
     * Child process:
     *     pid receives 0.
     *
     * If creation fails:
     *     pid receives -1 in the parent.
     *     No child is created.
     */

    pid_t pid = fork();

    /*
     * CASE 1: fork() FAILURE
     *
     * pid < 0 means Linux could not create the child process.
     * Only the parent process continues here.
     */

    if (pid < 0)
    {
        perror("Fork failed");
        return 1;
    }

    /*
     * CASE 2: CHILD PROCESS
     *
     * pid == 0 means this execution is happening in the child.
     *
     * getpid()  -> Child's own PID.
     * getppid() -> Child's parent's PID.
     */

    else if (pid == 0)
    {
        printf("This is the child process.\n");

        printf("Child PID  : %d\n", getpid());
        printf("Parent PID : %d\n", getppid());
        printf("fork() return value in child: %d\n", pid);
    }

    /*
     * CASE 3: PARENT PROCESS
     *
     * pid > 0 means this execution is happening in the parent.
     *
     * getpid() -> Parent's own PID.
     * pid      -> Child's PID returned by fork().
     */

    else
    {
        printf("This is the parent process.\n");

        printf("Parent PID : %d\n", getpid());
        printf("Child PID  : %d\n", pid);
        printf("fork() return value in parent: %d\n", pid);
    }

    /*
     * Both parent and child reach this return statement.
     *
     * Each process terminates independently.
     *
     * Note:
     * This program does not use wait().
     * Therefore, it does not guarantee that the parent waits
     * for the child to finish.
     */

    return 0;
}

/*
===============================================================================
                         HOW TO COMPILE AND RUN
===============================================================================



Execute the program using the following command:

   ./fork_basic

IMPORTANT REVISION POINTS:
    - One initial process.
    - fork() creates a child process.
    - Both processes continue after fork().
    - Parent receives child's PID.
    - Child receives 0.
    - Failure returns -1; no child is created.
    - Parent and child have separate virtual address spaces.
    - Linux uses Copy-on-Write (COW).
    - getpid() gives current process PID.
    - getppid() gives current process's parent PID.
    - Execution/output order is not guaranteed.

===============================================================================
*/

/*
Copy-on-Write (COW) in Linux
1. What is Copy-on-Write?
- Copy-on-Write (COW) is a memory management technique used by Linux.
- It avoids immediately copying the entire memory of a parent process when fork() creates a child.
- Parent and child initially share the same physical memory pages.
- A separate physical copy is created only when either process attempts to modify a shared page.

2. How does COW work?
1. Initially, only the parent process exists.
2. Parent calls fork().
3. Linux creates a child process.
4. Parent and child get separate virtual address spaces.
5. Initially, their corresponding virtual memory pages point to the same physical memory pages.
6. Linux marks the shared pages so that writes can trigger COW.
7. When either process tries to modify a shared page:
   - A page fault occurs.
   - Linux handles the fault.
   - A separate physical copy of that page is created for the writing process.
   - The writing process modifies its own copy.
8. Changes made by one process do not affect the other process.

3. Memory before and after COW
Before modification:
- Parent: x = 10
- Child: x = 10
- Both use the same physical memory page.
After child modifies the value:
- Parent: x = 10 (original page).
- Child: x = 20 (newly copied page).
- Both processes now have independent physical pages for that memory.

4. Why does Linux use COW?
- Avoids unnecessary memory copying.
- Reduces memory consumption.
- Improves fork() efficiency.
- Saves time when memory pages are never modified.
- Particularly useful when a process calls fork() followed by exec().

5. Important points for interviews
- COW stands for Copy-on-Write.
- It is a memory management optimization.
- Used during process creation with fork().
- Parent and child have separate virtual address spaces.
- Physical memory pages are initially shared where possible.
- A page is copied when a write requires a private copy.
- Modifications in one process do not affect the other process.
- COW avoids unnecessary copying of memory pages.

Remember: fork() creates a child process, while COW makes the process creation memory-efficient by delaying physical memory copying until a write occurs.
*/
