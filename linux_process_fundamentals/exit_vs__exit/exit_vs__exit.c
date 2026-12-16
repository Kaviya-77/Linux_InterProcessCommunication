
/*
===========================================================
       PRACTICAL 11: DIFFERENCE BETWEEN exit() AND _exit()
===========================================================

1. WHAT IS exit()?

   - exit() is a C standard library function.
   - It terminates the calling process normally.
   - Flushes buffered standard I/O streams.
   - Executes functions registered using atexit().
   - Performs normal C library cleanup.

   Header:
   #include <stdlib.h>

   Syntax:
   exit(0);

2. WHAT IS _exit()?

   - _exit() terminates the calling process immediately.
   - It does not perform C library cleanup.
   - Does not flush buffered standard I/O streams.
   - Does not execute atexit() handlers.
   - The operating system closes the process's file
     descriptors during process termination.

   Header:
   #include <unistd.h>

   Syntax:
   _exit(0);

3. DIFFERENCE BETWEEN exit() AND _exit():

   exit():
      - Flushes buffered output.
      - Executes atexit() handlers.
      - Performs C library cleanup.

   _exit():
      - Does not flush buffered output.
      - Does not execute atexit() handlers.
      - Skips C library cleanup.

   Both terminate the calling process.

4. WHY IS THIS IMPORTANT AFTER fork()?

   - Before fork(), parent may have pending data in its
     user-space stdio output buffer.
   - fork() creates a child with a separate copy of the
     parent's memory, including the pending buffer.
   - Parent and child now have independent copies.
   - If both processes call exit(), both may flush their
     copies of the same buffered data.
   - This can cause duplicate output.

5. EXPERIMENT 1: CHILD USES exit(0)

   - Parent prints a message before fork().
   - Output is redirected to a file.
   - stdout is fully buffered in this situation.
   - fork() copies the pending buffer into the child.
   - Child calls exit(0) and flushes its buffer.
   - Parent later terminates normally and flushes its copy.
   - Result: The buffered message appears twice.

6. EXPERIMENT 2: CHILD USES _exit(0)

   - Parent prints a message before fork().
   - fork() creates a separate copy of the buffer.
   - Child calls _exit(0).
   - Child terminates without flushing its buffer.
   - Parent terminates normally and flushes its own buffer.
   - Result: The buffered message appears only once.
   - Child's buffered printf() message is also not displayed.

7. WHY USE _exit() AFTER fork()?

   - Commonly used in a child process when it must terminate
     without running inherited C library cleanup.
   - Particularly useful if an exec() call fails.
   - Avoids flushing inherited stdio buffers and executing
     inherited atexit() handlers.

8. IMPORTANT OBSERVATIONS:

   - fork() copies the process's user-space memory.
   - Parent and child have separate virtual address spaces.
   - Each process has its own copy of the stdio buffer.
   - Flushing one process's buffer does not flush the other.
   - Redirecting stdout to a file helps demonstrate
     fully buffered output.
   - Output duplication depends on pending buffered data.
   - With terminal output, newline often causes line-buffer
     flushing, so the same duplication may not occur.

9. QUICK REVISION:

   exit()       -> Normal C library termination.
   _exit()      -> Process termination without C library cleanup.
   fork()       -> Creates a separate copy of process memory.
   stdio buffer -> User-space output buffer.
   exit()       -> Flushes buffered output.
   _exit()      -> Does not flush buffered output.
   atexit()     -> Registers functions executed by exit().

===========================================================
           END OF PRACTICAL 11 THEORY
===========================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid;

    printf("Message before fork");

    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        return 1;
    }
    else if (pid == 0)
    {
        printf("\nChild: Calling exit().\n");

        _exit(0);
    }
    else
    {
        int status;

        wait(&status);

        printf("\nParent: Child completed.\n");
    }

    return 0;
}
