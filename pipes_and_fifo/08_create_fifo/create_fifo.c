#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

int main(void)
{
    char *fifo_path = "/tmp/my_fifo";

    // Create FIFO
    if (mkfifo(fifo_path, 0666) == -1)
    {
        perror("mkfifo failed");
        return 1;
    }

    printf("FIFO created successfully!\n");

    // Check FIFO permissions
    struct stat fifo_info;

    if (stat(fifo_path, &fifo_info) == -1)
    {
        perror("stat failed");
        unlink(fifo_path);
        return 1;
    }

    printf("FIFO permissions: %o\n", fifo_info.st_mode & 0777);

    // Check whether the file is a FIFO
    if (S_ISFIFO(fifo_info.st_mode))
    {
        printf("Verified: It is a named pipe (FIFO).\n");
    }

    // Remove FIFO
    if (unlink(fifo_path) == 0)
    {
        printf("FIFO removed successfully!\n");
    }

    return 0;
}

/*
 * Creating and Checking FIFO:
 *
 * - mkfifo() creates a named pipe in the filesystem.
 * - stat() retrieves filesystem information.
 * - struct stat stores file information.
 * - st_mode contains file type and permission bits.
 * - S_ISFIFO() checks whether a file is a FIFO.
 * - unlink() removes the FIFO pathname.
 *
 * FIFO Permissions:
 *
 * - mkfifo(path, 0666) requests read/write for everyone.
 * - Actual permissions depend on the process umask.
 * - umask 0022 changes requested 0666 to actual 0644.
 * - st_mode & 0777 extracts permission bits.
 * - %o prints permissions in octal format.
 */