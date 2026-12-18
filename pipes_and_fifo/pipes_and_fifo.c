
/*
 * ============================================================
 *             PHASE 1 - PIPES AND FIFO
 *             COMPLETE THEORY NOTES
 * ============================================================
 *
 *
 * 1. WHAT IS IPC?
 *
 * - IPC stands for Inter-Process Communication.
 *
 * - IPC allows two or more processes to exchange data
 *   and coordinate their activities.
 *
 * - Every process normally has its own separate virtual
 *   address space.
 *
 * - One process cannot directly access another process's
 *   private memory.
 *
 * - IPC mechanisms provide a way for processes to
 *   communicate and share information.
 *
 *
 * 2. WHY DO PROCESSES NEED COMMUNICATION?
 *
 * Processes need communication for the following reasons:
 *
 * - Data sharing:
 *   One process sends data to another process.
 *
 * - Coordination:
 *   Processes coordinate their activities.
 *
 * - Synchronization:
 *   Processes control the order in which operations happen.
 *
 * - Task sharing:
 *   Different processes perform different tasks and
 *   exchange their results.
 *
 * Example:
 *
 *   A parent process collects data and sends it to a
 *   child process for processing.
 *
 *
 * 3. IPC MECHANISMS IN LINUX
 *
 * Common IPC mechanisms include:
 *
 * 1. Pipes:
 *    Communication between related processes.
 *
 * 2. FIFO (Named Pipes):
 *    Communication between related or unrelated processes.
 *
 * 3. Unix Domain Sockets:
 *    Communication between processes on the same machine.
 *
 * 4. Message Queues:
 *    Processes exchange messages through a queue.
 *
 * 5. Shared Memory:
 *    Multiple processes access a shared memory region.
 *
 * 6. Signals:
 *    One process notifies another process about an event.
 *
 * 7. TCP Sockets:
 *    Communication between processes over a network,
 *    including communication on the same machine.
 *
 *
 * 4. ANONYMOUS PIPES
 *
 * - A pipe is an IPC mechanism used to transfer data
 *   between processes.
 *
 * - An anonymous pipe is created using the pipe() system call.
 *
 * - It provides a unidirectional communication channel.
 *
 * - Data written into the pipe can be read from the other end.
 *
 * - A pipe has two ends:
 *
 *      Read end  - Used to receive data.
 *      Write end - Used to send data.
 *
 * - Anonymous pipes are commonly used between related
 *   processes, such as a parent and child.
 *
 * - Usually, the parent creates the pipe before calling fork().
 *   The child then inherits the pipe's file descriptors.
 *
 * - An anonymous pipe does not have a filesystem pathname.
 *
 * - Data flows in FIFO order (First In, First Out).
 *
 * IMPORTANT:
 *
 * pipe() creates two file descriptors:
 *
 *      fd[0] - Read end of the pipe.
 *      fd[1] - Write end of the pipe.
 *
 *
 * 5. FILE DESCRIPTORS IN PIPES
 *
 * - A file descriptor is a non-negative integer used
 *   by a process to access an open resource.
 *
 * - The pipe() system call creates two file descriptors.
 *
 *      fd[0] - Read end.
 *      fd[1] - Write end.
 *
 * Example:
 *
 *      int fd[2];
 *      pipe(fd);
 *
 * - After successful pipe creation:
 *
 *      fd[0] contains the read-end descriptor.
 *      fd[1] contains the write-end descriptor.
 *
 * - write(fd[1], data, size) sends data into the pipe.
 *
 * - read(fd[0], buffer, size) receives data from the pipe.
 *
 * - When a pipe is used for communication between a
 *   parent and child:
 *
 *      The parent and child inherit both descriptors.
 *
 * - Each process should close the pipe end it does not use.
 *
 * Example:
 *
 *      Parent writes and child reads:
 *
 *      Parent:
 *          Close fd[0].
 *          Use fd[1] to write.
 *
 *      Child:
 *          Close fd[1].
 *          Use fd[0] to read.
 *
 * - Closing unused ends is important for correct
 *   communication and EOF detection.
 *
 *
 * 6. PIPE BUFFER
 *
 * - A pipe has a kernel-managed buffer that temporarily
 *   stores data written by a process.
 *
 * - When a process writes data into a pipe, the data is
 *   placed in the pipe buffer.
 *
 * - Another process reads the data from the buffer.
 *
 * - Data is read in FIFO order:
 *
 *      First data written = First data read.
 *
 * - A pipe has a limited buffer capacity.
 *
 * - The capacity depends on the system and can vary.
 *
 * - If the pipe buffer becomes full, a blocking write()
 *   normally waits until space becomes available.
 *
 * - If the pipe buffer is empty, a blocking read()
 *   normally waits for data to arrive, provided a writer
 *   is still open.
 *
 * - PIPE_BUF is a POSIX-defined limit related to
 *   atomic writes to pipes.
 *
 * - Writes of PIPE_BUF bytes or fewer are atomic:
 *   their data will not be interleaved with data from
 *   other writers.
 *
 * - PIPE_BUF is not the same as the total pipe capacity.
 *
 *
 * 7. BLOCKING AND NON-BLOCKING PIPES
 *
 * BLOCKING MODE:
 *
 * - By default, pipe file descriptors operate in blocking mode.
 *
 * - A blocking read() waits when the pipe is empty and
 *   at least one write end is still open.
 *
 * - A blocking write() waits when the pipe buffer is full.
 *
 * - The process resumes when the required condition
 *   becomes available.
 *
 * NON-BLOCKING MODE:
 *
 * - A pipe can be configured for non-blocking I/O using
 *   fcntl() with the O_NONBLOCK flag.
 *
 * - A non-blocking read() does not wait when the pipe
 *   is empty and a writer is still open.
 *
 * - Instead, read() returns -1 and errno is set to EAGAIN
 *   or EWOULDBLOCK.
 *
 * - A non-blocking write() does not wait when the pipe
 *   cannot accept the requested data.
 *
 * - It may write some data or return -1 with EAGAIN
 *   or EWOULDBLOCK, depending on the available space
 *   and the size of the write.
 *
 * DIFFERENCE:
 *
 * Blocking:
 *      Process waits for the operation to become possible.
 *
 * Non-blocking:
 *      Process returns immediately if the operation
 *      cannot currently be completed.
 *
 *
 * 8. EOF IN PIPES
 *
 * - EOF stands for End Of File.
 *
 * - For a pipe, read() returns 0 when:
 *
 *      The pipe buffer is empty, AND
 *      All file descriptors referring to the write end
 *      of that pipe have been closed.
 *
 * - EOF tells the reader that no more data will arrive.
 *
 * IMPORTANT:
 *
 * - Closing only one write descriptor does not necessarily
 *   produce EOF.
 *
 * - If another process still has the write end open,
 *   the reader will not receive EOF.
 *
 * - Any data already present in the pipe buffer can still
 *   be read before EOF is returned.
 *
 * - The reader should close its read end when it no longer
 *   needs the pipe.
 *
 *
 * 9. NAMED PIPES (FIFO)
 *
 * - FIFO stands for First In, First Out.
 *
 * - A named pipe is also called a FIFO.
 *
 * - Unlike an anonymous pipe, a FIFO has a name and
 *   appears as a special file in the filesystem.
 *
 * - It allows processes to communicate through its
 *   filesystem pathname.
 *
 * - Unrelated processes can communicate using a FIFO.
 *
 * - A FIFO is created using mkfifo() or the mkfifo command.
 *
 * - Once opened, data is transferred through the FIFO
 *   using read() and write().
 *
 * - Like an anonymous pipe, a FIFO is a byte stream.
 *
 * - The FIFO pathname identifies the communication channel.
 *
 * IMPORTANT:
 *
 * - The FIFO filesystem entry is not the actual data buffer.
 *
 * - The kernel manages the data transferred through the FIFO.
 *
 *
 * 10. mkfifo()
 *
 * - mkfifo() is a system/library interface used to create
 *   a named pipe (FIFO).
 *
 * - It creates a special FIFO file in the filesystem.
 *
 * - It accepts:
 *
 *      1. Pathname of the FIFO.
 *      2. Permission mode.
 *
 * General syntax:
 *
 *      mkfifo(pathname, mode);
 *
 * Example:
 *
 *      mkfifo("/tmp/myfifo", 0666);
 *
 * - The FIFO can then be opened using open().
 *
 * - Processes use read() and write() to exchange data.
 *
 * - mkfifo() returns 0 on success and -1 on failure.
 *
 * - If the FIFO already exists, mkfifo() fails with EEXIST.
 *
 * - A FIFO can be removed using unlink() or the rm command
 *   when it is no longer needed.
 *
 *
 * 11. PIPE PERMISSIONS
 *
 * ANONYMOUS PIPE:
 *
 * - An anonymous pipe does not have a filesystem pathname.
 *
 * - Therefore, it does not have normal filesystem
 *   permissions like a regular file.
 *
 * FIFO:
 *
 * - A FIFO exists as a special file in the filesystem.
 *
 * - It has read, write and execute permission bits.
 *
 * - Permissions are specified when creating the FIFO
 *   using mkfifo().
 *
 * - The final permissions are also affected by the
 *   process's umask.
 *
 * - A process must have the required permissions to
 *   open and access the FIFO.
 *
 * - FIFO permissions can be inspected using ls -l.
 *
 *
 * 12. PIPE ERROR HANDLING
 *
 * Important system calls and their error handling:
 *
 * pipe():
 *
 * - Returns 0 on success.
 * - Returns -1 on failure.
 *
 * fork():
 *
 * - Returns child PID in the parent.
 * - Returns 0 in the child.
 * - Returns -1 on failure.
 *
 * read():
 *
 * - Returns the number of bytes successfully read.
 * - Returns 0 when EOF is reached.
 * - Returns -1 on error.
 *
 * write():
 *
 * - Returns the number of bytes successfully written.
 * - Returns -1 on error.
 * - A successful write() may write fewer bytes than
 *   requested, so the return value must be checked.
 *
 * close():
 *
 * - Returns 0 on success.
 * - Returns -1 on failure.
 *
 * mkfifo():
 *
 * - Returns 0 on success.
 * - Returns -1 on failure.
 *
 * IMPORTANT ERRORS:
 *
 * EBADF:
 *      Invalid file descriptor.
 *
 * EPIPE:
 *      Attempt to write when no read ends remain open.
 *
 * EAGAIN / EWOULDBLOCK:
 *      Non-blocking operation cannot proceed immediately.
 *
 * EINTR:
 *      System call was interrupted by a signal.
 *
 * EEXIST:
 *      FIFO already exists when mkfifo() is called.
 *
 * ENOENT:
 *      Required pathname does not exist.
 *
 * EACCES:
 *      Permission denied.
 *
 * SIGPIPE:
 *      Writing to a pipe or FIFO with no readers can
 *      generate SIGPIPE.
 *
 * - If SIGPIPE is ignored or handled, write() can fail
 *   with EPIPE.
 *
 * GOOD PRACTICE:
 *
 * - Always check system call return values.
 * - Use perror() to display error descriptions.
 * - Close unused file descriptors.
 * - Handle partial reads and writes where necessary.
 * - Handle EOF correctly.
 *
 *
 * 13. PIPE VS FIFO
 *
 * ANONYMOUS PIPE:
 *
 * - Created using pipe().
 * - Does not have a filesystem pathname.
 * - Commonly used between related processes.
 * - Created in memory by the kernel.
 * - Provides a byte-stream communication channel.
 *
 * FIFO (NAMED PIPE):
 *
 * - Created using mkfifo().
 * - Has a filesystem pathname.
 * - Can be used by unrelated processes.
 * - Requires processes to open the FIFO.
 * - Provides a byte-stream communication channel.
 *
 * COMMON FEATURES:
 *
 * - Both are IPC mechanisms.
 * - Both transfer data in FIFO order.
 * - Both use read() and write().
 * - Both have a kernel-managed buffer.
 * - Both support blocking and non-blocking I/O.
 * - Both are byte streams; they do not preserve
 *   application-level message boundaries.
 *
 *
 * ============================================================
 *                    QUICK REVISION
 * ============================================================
 *
 * pipe()       - Creates an anonymous pipe.
 * fd[0]        - Read end.
 * fd[1]        - Write end.
 * read()       - Reads data from a pipe.
 * write()      - Writes data into a pipe.
 * close()      - Closes a file descriptor.
 * fork()       - Child inherits pipe descriptors.
 * PIPE_BUF     - Limit for atomic pipe writes.
 * O_NONBLOCK   - Enables non-blocking I/O.
 * EOF          - No writers remain and buffered data is drained.
 * FIFO         - Named pipe.
 * mkfifo()     - Creates a FIFO.
 * unlink()     - Removes the FIFO filesystem entry.
 * EPIPE        - No readers remain.
 * EAGAIN       - Non-blocking operation cannot proceed now.
 *
 * ============================================================
 *                  END OF THEORY NOTES
 * ============================================================
 */


