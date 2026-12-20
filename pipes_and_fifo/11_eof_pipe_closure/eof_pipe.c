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

        ssize_t bytes_read;

        while ((bytes_read = read(fd[0], buffer, sizeof(buffer))) > 0)
        {
            printf("Child: Received %zd bytes: ", bytes_read);
            fwrite(buffer, 1, bytes_read, stdout);
            printf("\n");
        }

        if (bytes_read == 0)
        {
            printf("Child: EOF received. No more data available.\n");
        }
        else
        {
            perror("read failed");
        }

        close(fd[0]);
    }
    else
    {
        // Parent process: Writer
        close(fd[0]);

        char message[] = "Hello from Parent!";

        write(fd[1], message, sizeof(message) - 1);

        printf("Parent: Message written into pipe.\n");

        close(fd[1]);

        printf("Parent: Write end closed.\n");

        wait(NULL);
    }

    return 0;
}

/*
Output:
Parent: Message written into pipe.
Parent: Write end closed.
Child: Received 18 bytes: Hello from Parent!
Child: EOF received. No more data available.
*/
/*
 * EOF and Pipe Closure:
 *
 * - EOF stands for End Of File.
 * - read() returns 0 when EOF is reached.
 * - EOF occurs when the pipe buffer is empty
 *   and all write ends are closed.
 * - Closing the write end signals the reader
 *   that no more data will arrive.
 * - close() releases a file descriptor.
 */