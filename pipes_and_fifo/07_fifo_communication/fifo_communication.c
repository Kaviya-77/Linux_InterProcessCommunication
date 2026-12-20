#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>

int main(void)
{
    char *fifo_path = "/tmp/my_fifo";

    char message[] = "Hello from FIFO!";
    char buffer[100];

    // Create FIFO
    if (mkfifo(fifo_path, 0666) == -1)
    {
        perror("mkfifo failed");
        return 1;
    }

    printf("FIFO created successfully!\n");

    pid_t pid = fork();

    if (pid == -1)
    {
        perror("fork failed");
        unlink(fifo_path);
        return 1;
    }

    if (pid == 0)
    {
        // Child: Writer

        int write_fd = open(fifo_path, O_WRONLY);

        if (write_fd == -1)
        {
            perror("open failed");
            exit(1);
        }

        write(write_fd, message, strlen(message));

        printf("Child: Message written into FIFO.\n");

        close(write_fd);
    }
    else
    {
        // Parent: Reader

        int read_fd = open(fifo_path, O_RDONLY);

        if (read_fd == -1)
        {
            perror("open failed");
            unlink(fifo_path);
            wait(NULL);
            return 1;
        }

        ssize_t bytes_read = read(read_fd, buffer, sizeof(buffer) - 1);

        if (bytes_read == -1)
        {
            perror("read failed");
            close(read_fd);
            unlink(fifo_path);
            wait(NULL);
            return 1;
        }

        buffer[bytes_read] = '\0';

        printf("Parent: Received message: %s\n", buffer);

        close(read_fd);

        wait(NULL);
    }

    // Remove FIFO
    unlink(fifo_path);

    return 0;
}
/*
FIFO operation	Blocking behaviour
open(O_WRONLY)	Waits for a reader
open(O_RDONLY)	Waits for a writer
read()	Waits if FIFO is empty and a writer remains open
*/
/*
 * FIFO (Named Pipe) Communication:
 *
 * - FIFO is a named pipe used for inter-process communication.
 * - Created using mkfifo().
 * - Has a pathname in the filesystem.
 * - Supports communication between related and unrelated processes.
 * - open() opens the FIFO for reading or writing.
 * - write() sends data; read() receives data.
 * - Blocking open() waits for the other end to open.
 * - unlink() removes the FIFO from the filesystem.
 *
 * mkfifo():
 *
 * - Syntax: mkfifo(pathname, mode).
 * - Returns 0 on success and -1 on failure.
 * - EEXIST: FIFO pathname already exists.
 *
 * FIFO Permissions:
 *
 * - 0666 = rw-rw-rw- (read and write for everyone).
 * - 0644 = rw-r--r-- (owner read/write, others read).
 * - 0600 = rw------- (owner read/write only).
 * - 0777 = rwxrwxrwx (all permissions for everyone).
 * - 0xxx: Owner, group and others permission values.
 * - r = 4 (read), w = 2 (write), x = 1 (execute).
 * - Actual permissions are affected by umask.
 *
 * Communication: Writer -> FIFO -> Reader
 */
 /*
  * Output:
  * FIFO created successfully!
  * Child: Message written into FIFO.
  * Parent: Received message: Hello from FIFO!
  */