#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    int fd[2];

    char message[] = "Hello from pipe!";

    if (pipe(fd) == -1)
    {
        perror("pipe failed");
        return 1;
    }

    printf("Pipe created successfully!\n");

    // Write data into the pipe
    ssize_t bytes_written = write(fd[1], message, strlen(message));

    if (bytes_written == -1)
    {
        perror("write failed");
        close(fd[0]);
        close(fd[1]);
        return 1;
    }

    printf("Message written into pipe successfully!\n");
    printf("Bytes written: %zd\n", bytes_written);

    close(fd[0]);
    close(fd[1]);

    return 0;
}

/*
 * Writing Data into a Pipe:
 *
 * - write() is used to send data into a pipe.
 * - fd[1] represents the write end.
 * - Data is temporarily stored in the kernel pipe buffer.
 * - write() returns the number of bytes successfully written.
 * - strlen() returns the string length excluding '\0'.
 * - Data written into a pipe must be read using read().
 */

 /*Output
Pipe created successfully!
Message written into pipe successfully!
Bytes written: 16
 */