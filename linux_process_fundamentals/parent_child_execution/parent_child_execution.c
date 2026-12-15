#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void){
    pid_t pid=fork();

    if(pid<0){
        perror("Fork failed");
        return 1;
    }
    else if(pid==0){
        for(int i=0;i<5;i++){
            printf("Child Process is Executing\n");
            printf("Child PID : %d\n",getpid());
        }
    }
    else{
        for(int i=0;i<5;i++){
            printf("Parent Process is Executing\n");
            printf("Parent PID : %d\n",getpid());
        }
    }
    return 0;
}
/*Output:
kaviya_k@LAPTOP-BQC6TG5R:~/linux_ipc_in_c/linux_process_fundamentals/parent_child_execution$ ./parent_child_execution
Parent Process is Executing
Parent PID : 21903
Parent Process is Executing
Parent PID : 21903
Parent Process is Executing
Parent PID : 21903
Parent Process is Executing
Parent PID : 21903
Parent Process is Executing
Parent PID : 21903
Child Process is Executing
Child PID : 21904
Child Process is Executing
Child PID : 21904
Child Process is Executing
Child PID : 21904
Child Process is Executing
Child PID : 21904
Child Process is Executing
Child PID : 21904
kaviya_k@LAPTOP-BQC6TG5R:~/linux_ipc_in_c/linux_process_fundamentals/parent_child_execution$ 
*/