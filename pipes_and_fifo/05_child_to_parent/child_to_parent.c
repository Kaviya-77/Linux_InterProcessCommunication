#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

int main(void)
{
    int fd[2];
    pid_t pid;

    char message[] = "Hello Parent! I'm Good";
    char buffer[100];

    // Create pipe
    if (pipe(fd) == -1)
    {
        perror("pipe failed");
        return 1;
    }

    // Create child process
    pid = fork();

    if (pid == -1)
    {
        perror("fork failed");
        close(fd[0]);
        close(fd[1]);
        return 1;
    }

    if (pid == 0)
    {
        // Child process
        close(fd[0]);

        write(fd[1], message, strlen(message));

        printf("Child: Message sent to parent.\n");

        close(fd[1]);
    }
    else
    {
        // Parent process
        close(fd[1]);

        ssize_t bytes_read = read(fd[0], buffer, sizeof(buffer) - 1); // read() can read a maximum of 99 bytes.The remaining 1 byte is reserved for '\0'.

        if (bytes_read == -1)
        {
            perror("read failed");
            close(fd[0]);
            wait(NULL);
            return 1;
        }

        buffer[bytes_read] = '\0';

        printf("Parent: Received message: %s\n", buffer);

        close(fd[0]);

        wait(NULL);
    }

    return 0;
}
/*
 * Child-to-Parent Communication Using Pipe:
 *
 * - Create a pipe before calling fork().
 * - Child inherits the pipe file descriptors.
 * - Child sends data using fd[1] (write end).
 * - Parent receives data using fd[0] (read end).
 * - Child closes the unused read end.
 * - Parent closes the unused write end.
 * - wait(NULL) collects the child's exit status.
 *
 * Communication: Child -> Pipe -> Parent
 */

 /*Output
Child: Message sent to parent.
Parent: Received message: Hello Parent! I'm Good
 */