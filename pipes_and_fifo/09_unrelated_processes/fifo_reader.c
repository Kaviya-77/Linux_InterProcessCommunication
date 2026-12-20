#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define FIFO_PATH "/tmp/unrelated_fifo"

int main()
{
    int fd;
    char buffer[100];

    fd = open(FIFO_PATH, O_RDONLY);

    if (fd == -1)
    {
        perror("open failed");
        return 1;
    }

    printf("Reader: FIFO opened. Waiting for message...\n");

    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);

    if (bytes_read == -1)
    {
        perror("read failed");
        close(fd);
        return 1;
    }

    buffer[bytes_read] = '\0';

    printf("Reader: Received message: %s\n", buffer);

    close(fd);

    return 0;
}

/*
 * Communication Between Unrelated Processes Using FIFO:
 *
 * - Unrelated processes do not share a parent-child relationship.
 * - FIFO allows unrelated processes to communicate.
 * - Both processes open the same FIFO pathname.
 * - O_RDONLY opens the FIFO for reading.
 * - O_WRONLY opens the FIFO for writing.
 * - open() blocks until the other process opens the FIFO.
 * - write() sends data through the FIFO.
 * - read() receives data from the FIFO.
 * - close() closes the file descriptor.
 */