#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int fd[2];
    char buffer[100];

    if (pipe(fd) == -1)
    {
        perror("pipe failed");
        return 1;
    }

    pid_t pid = fork();

    if (pid == -1)
    {
        perror("fork failed");
        return 1;
    }

    if (pid == 0)
    {
        // Child process: Reader
        close(fd[1]);

        printf("Child: Waiting to read from pipe...\n");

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
    else
    {
        // Parent process: Writer
        close(fd[0]);

        printf("Parent: Waiting for 3 seconds before writing...\n");

        sleep(3);

        char message[] = "Hello from Parent!";

        write(fd[1], message, sizeof(message) - 1);

        printf("Parent: Message written into pipe.\n");

        close(fd[1]);

        wait(NULL);
    }

    return 0;
}
/*
 * Blocking Behaviour of Pipes:
 *
 * - A pipe is blocking by default.
 * - read() blocks when the pipe is empty and
 *   at least one write end is open.
 * - read() resumes when data becomes available.
 * - write() adds data to the pipe buffer.
 * - Blocking operations provide synchronization
 *   between communicating processes.
 */

 /*
Output:
Parent: Waiting for 3 seconds before writing...
Child: Waiting to read from pipe...
Parent: Message written into pipe.
Child: Received message: Hello from Parent!
 */