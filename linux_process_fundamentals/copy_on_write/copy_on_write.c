#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int global_variable=100;

int main(void){
    int local_variable=500;

    printf("Before fork():\n");
    printf("Global variable value and Address = %d\n, %p\n", global_variable, (void*)&global_variable);
    printf("Local variable value and Address = %d\n, %p\n", local_variable, (void*)&local_variable);

    pid_t pid=fork();
    if(pid<0){
        perror("Fork failed");
        return 1;
    }
    else if(pid==0){
        printf("Child Process: initial global variable value and Address = %d\n, %p\n", global_variable, (void*)&global_variable);
        printf("Child Process: initial local variable value and Address = %d\n, %p\n", local_variable, (void*)&local_variable);

        global_variable=200;
        local_variable=600;

        printf("Child Process: modified global variable value and Address = %d\n, %p\n", global_variable, (void*)&global_variable);
        printf("Child Process: modified local variable value and Address = %d\n, %p\n", local_variable, (void*)&local_variable);
        printf("Child PID : %d\n",getpid());
    }
    else{
        printf("Parent Process: initial global variable value and Address = %d\n, %p\n", global_variable, (void*)&global_variable);
        printf("Parent Process: initial local variable value and Address = %d\n, %p\n", local_variable, (void*)&local_variable);

        global_variable=300;
        local_variable=700;

        printf("Parent Process: modified global variable value and Address = %d\n, %p\n", global_variable, (void*)&global_variable);
        printf("Parent Process: modified local variable value and Address = %d\n, %p\n", local_variable, (void*)&local_variable);
        printf("Parent PID : %d\n",getpid());
    }


}

/*
 * CONCEPT: COPY-ON-WRITE (COW) USING fork()
 *
 * 1. Before fork():
 *    - Only the parent process exists.
 *    - Global variable is stored in the Data Segment.
 *    - Local variable is stored in the Stack.
 *    - Both variables have their own virtual addresses.
 *
 * 2. During fork():
 *    - Linux creates a child process.
 *    - The child gets the same initial memory contents as the parent.
 *    - Parent and child get separate virtual address spaces.
 *    - Initially, their memory pages can share the same physical pages.
 *
 * 3. After fork():
 *    - Both processes initially see the same variable values.
 *    - Parent and child can have the same virtual addresses.
 *    - However, they maintain independent variable values.
 *
 * 4. Why are the addresses the same?
 *    - The addresses printed using %p are virtual addresses.
 *    - Each process has its own virtual address space.
 *    - Linux can use the same virtual address in both processes.
 *    - The same virtual address does not necessarily mean the same
 *      physical memory address.
 *
 * 5. Copy-on-Write:
 *    - Linux uses Copy-on-Write to make fork() memory-efficient.
 *    - Initially, corresponding memory pages can share physical memory.
 *    - When a process modifies a shared page, Linux creates a private copy.
 *    - The process modifies its own copy.
 *    - Changes made by the parent do not affect the child.
 *    - Changes made by the child do not affect the parent.
 *
 * 6. Practical observations:
 *    - Global variable address is the same in parent and child.
 *    - Local variable address is also the same in parent and child.
 *    - Parent and child have different modified values.
 *    - Global variables are typically stored in the Data Segment.
 *    - Local variables are typically stored in the Stack.
 *
 * 7. Important points:
 *    - fork() creates a separate process.
 *    - Each process has its own virtual address space.
 *    - Same virtual address does not mean same physical memory.
 *    - Copy-on-Write copies memory pages only when a private copy is needed.

 1. Before modification
Initially, Linux can map both processes' virtual addresses to the same physical page.
2. After modification
Suppose:
- Parent changes the value to 300.
- Child changes the value to 200.
Linux creates private copies of the affected pages.seperate physical pages for each process.
 */