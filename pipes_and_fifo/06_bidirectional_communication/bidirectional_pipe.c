#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

int main(void)
{
    int pipe1[2], pipe2[2]; //pipe1 for parent-to-child communication, pipe2 for child-to-parent communication
    pid_t pid;

    char parent_message[] = "Hello Child! How are you?";
    char child_message[] = "Hello Parent! I'm good, thanks for asking.";

    char buffer[100];

    // Create two pipes
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1)
    {
        perror("pipe failed");
        return 1;
    }

    pid = fork();

    if (pid == -1)
    {
        perror("fork failed");
        return 1;
    }

    if (pid == 0)
    {
        // Child process

        close(pipe1[1]); // Close write end of pipe1 (parent-to-child)
        close(pipe2[0]); // Close read end of pipe2 (child-to-parent)

        // Read message from parent
        ssize_t bytes_read = read(pipe1[0], buffer, sizeof(buffer) - 1);

        if (bytes_read == -1)
        {
            perror("read failed");
            exit(1);
        }

        buffer[bytes_read] = '\0';

        printf("Child received: %s\n", buffer);

        // Send message to parent
        write(pipe2[1], child_message, strlen(child_message));

        printf("Child sent: %s\n", child_message);

        close(pipe1[0]);
        close(pipe2[1]);
    }
    else
    {
        // Parent process

        close(pipe1[0]); // Close read end of pipe1 (parent-to-child)
        close(pipe2[1]); // Close write end of pipe2 (child-to-parent)

        // Send message to child
        write(pipe1[1], parent_message, strlen(parent_message));

        printf("Parent sent: %s\n", parent_message);

        // Read message from child
        ssize_t bytes_read = read(pipe2[0], buffer, sizeof(buffer) - 1);

        if (bytes_read == -1)
        {
            perror("read failed");
            close(pipe1[1]);
            close(pipe2[0]);
            wait(NULL);
            return 1;
        }

        buffer[bytes_read] = '\0';

        printf("Parent received: %s\n", buffer);

        close(pipe1[1]);
        close(pipe2[0]);

        wait(NULL);
    }

    return 0;
}
/*
 * Bidirectional Communication Using Two Pipes:
 *
 * - A single pipe supports one-way communication.
 * - Two pipes are required for bidirectional communication.
 * - Pipe 1: Parent -> Child.
 * - Pipe 2: Child -> Parent.
 * - Both processes inherit pipe descriptors after fork().
 * - Each process closes its unused pipe ends.
 * - read() receives data; write() sends data.
 *
 * Communication: Parent <-> Child
 */

 /*Output:
 Parent sent: Hello Child! How are you?
Child received: Hello Child! How are you?
Child sent: Hello Parent! I'm good, thanks for asking.
Parent received: Hello Parent! I'm good, thanks for asking.
 */