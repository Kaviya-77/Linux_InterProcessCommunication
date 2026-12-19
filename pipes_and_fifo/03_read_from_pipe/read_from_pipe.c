#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    int fd[2];

    char message[] = "Hello Kaviya!";
    char buffer[100];

    // Create an anonymous pipe
    if (pipe(fd) == -1)
    {
        perror("pipe failed");
        return 1;
    }

    // Write data into the pipe
    if (write(fd[1], message, strlen(message)) == -1)
    {
        perror("write failed");
        close(fd[0]);
        close(fd[1]);
        return 1;
    }

    // Read data from the pipe
    ssize_t bytes_read = read(fd[0], buffer, sizeof(buffer) - 1);

    if (bytes_read == -1)
    {
        perror("read failed");
        close(fd[0]);
        close(fd[1]);
        return 1;
    }

    buffer[bytes_read] = '\0';

    printf("Data read from pipe: %s\n", buffer);
    printf("Bytes read: %zd\n", bytes_read);

    close(fd[0]);
    close(fd[1]);

    return 0;
}

/*
 * ssize_t:
 *
 * - ssize_t is a signed integer data type.
 * - Used to store the number of bytes read or written.
 * - Can store positive values, 0, and -1.
 * - read() returns -1 if an error occurs.
 *
 * size_t vs ssize_t:
 *
 * - size_t: Unsigned type, represents sizes and lengths.
 * - ssize_t: Signed type, represents read/write return values.
 *
 * Example:
 * size_t buffer_size = sizeof(buffer);
 * ssize_t bytes_read = read(fd[0], buffer, buffer_size);
 */
 /*
 * Reading Data from a Pipe:
 *
 * - read() is used to receive data from a pipe.
 * - fd[0] represents the read end.
 * - Received data is stored in a buffer.
 * - read() returns the number of bytes actually read.
 * - read() returns 0 when EOF is reached.
 * - read() returns -1 when an error occurs.
 * - A blocking read waits if the pipe is empty
 *   and at least one write end is still open.
 */
 /*Output
 Data read from pipe: Hello Kaviya!
Bytes read: 13
 */
