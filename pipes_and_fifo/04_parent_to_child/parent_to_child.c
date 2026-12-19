#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

int main(void)
{
    int fd[2];
    pid_t pid;

    char message[] = "Hello Child!, How are you?";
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

    if (pid > 0)
    {
        // Parent process
        close(fd[0]);

        write(fd[1], message, strlen(message));

        printf("Parent: Message sent to child.\n");

        close(fd[1]);

        wait(NULL);
    }
    else
    {
        // Child process
        close(fd[1]);

        ssize_t bytes_read = read(fd[0], buffer, sizeof(buffer) - 1);

        if (bytes_read == -1)
        {
            perror("read failed");
            close(fd[0]);
            return 1;
        }

        buffer[bytes_read] = '\0';

        printf("Child: Received message: %s\n", buffer);

        close(fd[0]);
    }

    return 0;
}
/*
 * Parent-to-Child Communication Using Pipe:
 *
 * - Create a pipe before calling fork().
 * - Child inherits the parent's pipe file descriptors.
 * - Parent sends data using fd[1] (write end).
 * - Child receives data using fd[0] (read end).
 * - Parent closes the unused read end.
 * - Child closes the unused write end.
 * - wait(NULL) makes the parent wait for the child.
 *
 * Communication: Parent -> Pipe -> Child
 */
 /*Output
 Parent: Message sent to child.
Child: Received message: Hello Child!, How are you?
 */