#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void){
    int variable=100;
    pid_t pid=fork();

    if(pid<0){
        perror("Fork failed");
        return 1;
    }
    else if(pid==0){
        printf("Child Process: initial variable value= %d\n", variable);
        variable=200;
        printf("Child Process: modified variable value= %d\n", variable);
        printf("Child PID : %d\n",getpid());
    }
    else{
        printf("Parent Process: initial variable value= %d\n", variable);
        variable=300;
        printf("Parent Process: modified variable value= %d\n", variable);
        printf("Parent PID : %d\n",getpid());
    }
    return 0;
}

/*
 * CONCEPT: INDEPENDENT MEMORY OF PARENT AND CHILD PROCESSES
 *
 * 1. Before fork():
 *    - Only one process (parent) exists.
 *    - The global variable value is initialized to 100.
 *
 * 2. During fork():
 *    - Linux creates a child process.
 *    - The child receives the parent's memory contents.
 *    - Both processes have separate virtual address spaces.
 *
 * 3. After fork():
 *    - Parent and child have their own logical copies of variables.
 *    - Initially, both processes see the same variable value (100).
 *    - Both processes continue execution from the statement after fork().
 *
 * 4. Variable modification:
 *    - Parent changes value from 100 to 300.
 *    - Child changes value from 100 to 200.
 *    - Parent's modification does not affect the child.
 *    - Child's modification does not affect the parent.
 *    - Each process maintains its own independent variable value.
 *
 * 5. Copy-on-Write (COW):
 *    - Linux uses Copy-on-Write to optimize fork().
 *    - Initially, corresponding memory pages can share physical memory.
 *    - These pages are protected against writing.
 *    - When a process modifies a shared page, Linux creates a private copy.
 *    - The modification is performed on that process's private page.
 *    - Memory is copied at page granularity, not just for the modified variable.
 *    - This avoids unnecessary copying of memory during fork().
 *
 * 6. Important observations:
 *    - Parent and child have different PIDs.
 *    - Both initially see the same variable value.
 *    - Their modified values remain independent.
 *    - Execution order of parent and child is not guaranteed.
 *    - fork() creates a separate process with a separate virtual address space.
 *    - Changes to ordinary private variables are not shared between processes.
 *    - Copy-on-Write improves fork() memory efficiency.
 *    - Shared memory is required when processes need to modify common data.
 */