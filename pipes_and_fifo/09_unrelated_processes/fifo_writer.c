#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define FIFO_PATH "/tmp/unrelated_fifo"

int main()
{
    int fd;
    char message[] = "Hello from unrelated process!";

    fd = open(FIFO_PATH, O_WRONLY);

    if (fd == -1)
    {
        perror("open failed");
        return 1;
    }

    ssize_t bytes_written = write(fd, message, strlen(message));

    if (bytes_written == -1)
    {
        perror("write failed");
        close(fd);
        return 1;
    }

    printf("Writer: Message sent successfully.\n");
    printf("Writer: Bytes written: %zd\n", bytes_written);

    close(fd);

    return 0;
}

/*
Output:
Reader: FIFO opened. Waiting for message...
Reader: Received message: Hello from unrelated process!

Writer: Message sent successfully.
Writer: Bytes written: 29
*/