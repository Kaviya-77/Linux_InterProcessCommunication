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

 /*
 Output:
FIFO created successfully!
FIFO permissions: 644
Verified: It is a named pipe (FIFO).
FIFO removed successfully!

to the check the system mask - umask
to get the desired umask value, you can use the command `umask` in the terminal. The umask value determines the default permission bits that are masked out when creating new files or directories.
in our system, the umask value is 0022, which means that when we create a FIFO with requested permissions of 0666, the actual permissions will be 0644 (rw-r--r--). This is because the umask masks out the write permission for group and others.
to change the umask value, you can use the command `umask <new_value>` in the terminal. For example, to set the umask to 0000 (no permissions masked), you can run `umask 0000`. After changing the umask, any new files or directories created will have the requested permissions without any bits being masked out.
after this we can restore the umask value to its original state by running `umask 0022` again. This will ensure that any new files or directories created will have the default permissions as per the original umask setting.
 */