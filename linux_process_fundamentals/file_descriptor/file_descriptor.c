/*
 * FILE DESCRIPTORS (FD)
 *
 * 1. WHAT IS A FILE DESCRIPTOR?
 *
 * - A file descriptor is a non-negative integer used by a
 *   process to identify and access an open file or I/O resource.
 *
 * - It acts as a reference to an open resource.
 *
 * - Examples of resources:
 *      Files
 *      Pipes
 *      Sockets
 *      Terminal input/output
 *
 * Example:
 *      int fd = open("data.txt", O_RDONLY);
 *
 * - Assume Linux returns 3.
 * - The variable fd contains 3.
 * - FD 3 is used to access the opened file.
 * - The number 3 is not the actual file; it is a reference
 *   used by the process to access the open resource.
 *
 *
 * 2. STANDARD FILE DESCRIPTORS
 *
 * Linux normally provides three standard file descriptors
 * when a process starts:
 *
 *      FD 0 - stdin  (Standard Input)
 *      FD 1 - stdout (Standard Output)
 *      FD 2 - stderr (Standard Error)
 *
 * - stdin:
 *      Used to receive input, normally from the keyboard.
 *
 * - stdout:
 *      Used to display normal program output, normally
 *      on the terminal.
 *
 * - stderr:
 *      Used to display error messages, normally on the terminal.
 *
 * Example:
 *
 *      printf("Hello");
 *
 *      - printf() normally writes to stdout (FD 1).
 *
 *      fprintf(stderr, "Error!");
 *
 *      - Writes to stderr (FD 2).
 *
 *
 * 3. HOW DOES A PROCESS USE A FILE DESCRIPTOR?
 *
 * - When a process opens a file using open(), Linux returns
 *   a file descriptor.
 *
 * - The process uses that descriptor with system calls such
 *   as read() and write().
 *
 * Example:
 *
 *      int fd = open("data.txt", O_RDONLY);
 *      read(fd, buffer, sizeof(buffer));
 *
 * - If open() returns 3, read() uses FD 3 to read from
 *   the opened file.
 *
 *
 * 4. FILE DESCRIPTOR INHERITANCE USING fork()
 *
 * - Every process has its own file descriptor table.
 *
 * - When a parent process calls fork(), the child inherits
 *   copies of the parent's open file descriptors.
 *
 * Example:
 *
 *      Parent opens data.txt and receives FD 3.
 *
 *      Parent calls fork().
 *
 *      Parent has FD 3.
 *      Child also has FD 3.
 *
 * - Both descriptors refer to the same open file description
 *   maintained by the kernel.
 *
 *
 * 5. WHAT IS AN OPEN FILE DESCRIPTION?
 *
 * - The open file description is a kernel-maintained
 *   structure containing information about an open file.
 *
 * - It maintains information such as:
 *
 *      File offset (current reading/writing position)
 *      File status flags
 *
 * - Parent and child have separate file descriptor table
 *   entries, but their inherited descriptors refer to
 *   the same open file description.
 *
 * - Therefore, they share the file offset and file status
 *   flags.
 *
 * Example:
 *
 *      If the parent reads 5 bytes from a file, the shared
 *      file offset advances by 5 bytes.
 *
 *      When the child reads next, it starts from the
 *      updated file position.
 *
 *
 * 6. CLOSING INHERITED FILE DESCRIPTORS
 *
 * - If the parent closes FD 3, the child's FD 3 does not
 *   automatically close.
 *
 * - Each process has its own file descriptor table entry.
 *
 * - The underlying open file description remains available
 *   while references to it still exist.
 *
 *
 * 7. FILE DESCRIPTORS AND exec()
 *
 * - By default, open file descriptors remain open after
 *   a successful exec() call.
 *
 * - FD_CLOEXEC (close-on-exec flag) can be used to close
 *   a file descriptor automatically during successful exec().
 *
 *
 * IMPORTANT INTERVIEW POINTS:
 *
 * 1. A file descriptor is a non-negative integer.
 *
 * 2. FD 0 = stdin, FD 1 = stdout, FD 2 = stderr.
 *
 * 3. open() returns a file descriptor on success.
 *
 * 4. A process uses file descriptors with read(), write(),
 *    and other I/O system calls.
 *
 * 5. fork() makes the child inherit the parent's open
 *    file descriptors.
 *
 * 6. Parent and child have separate descriptor table entries.
 *
 * 7. Inherited descriptors refer to the same open file
 *    description.
 *
 * 8. File offset and file status flags are shared.
 *
 * 9. Closing a descriptor in one process does not
 *    automatically close the corresponding descriptor
 *    in the other process.
 *
 * 10. File descriptors remain open after exec() by default.
 *
 * REMEMBER:
 *
 * File Descriptor = Integer reference used by a process
 *                   to access an open resource.
 */