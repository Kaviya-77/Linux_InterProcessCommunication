#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main(void)
{
    int fd[2];

    // Create an anonymous pipe
    if (pipe(fd) == -1)
    {
        perror("pipe failed");
        return 1;
    }

    printf("Pipe created successfully!\n");

    printf("Read end FD  : %d\n", fd[0]);
    printf("Write end FD : %d\n", fd[1]);

    close(fd[0]);
    close(fd[1]);

    return 0;
}

/*
Our process's file descriptors
default open file descriptors:
FD 0
Standard input
FD 1
Standard output
FD 2
Standard error


FD 3
Pipe read end
FD 4
Pipe write end
*/

/*
Output:
Pipe created successfully!
Read end FD  : 3
Write end FD : 4
*/