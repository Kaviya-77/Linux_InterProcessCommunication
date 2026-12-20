/*
- bind() → Assigns a local address to a socket.
- connect() → Client requests a connection to a server.
- accept() → Server accepts an incoming client connection.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_PATH "/tmp/uds_bind_socket"

int main()
{
    int server_fd;
    struct sockaddr_un server_addr;

    // Create Unix Domain Socket
    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("socket");
        return 1;
    }

    printf("Socket created successfully!\n");

    // Remove an existing socket file, if present
    unlink(SOCKET_PATH);

    // Configure socket address
    memset(&server_addr, 0, sizeof(server_addr)); //The structure may contain garbage values if it is an uninitialized local variable. By using memset(), we make all its bytes zero before assigning the required fields.
    server_addr.sun_family = AF_UNIX; 
    strcpy(server_addr.sun_path, SOCKET_PATH);

    // Bind socket to the pathname //bind creates a socket file-system entry at that location.
    //int bind(int sockfd, const struct sockaddr *addr,socklen_t addrlen);
    if (bind(server_fd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) == -1)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    printf("Socket bound successfully!\n");
    printf("Socket path: %s\n", SOCKET_PATH);

    close(server_fd);
    unlink(SOCKET_PATH);

    printf("Socket closed and pathname removed.\n");

    return 0;
}
/*
Output:
Socket created successfully!
Socket bound successfully!
Socket path: /tmp/uds_bind_socket
Socket closed and pathname removed.
*/


/*
 * ================================================================
 * UNIX DOMAIN SOCKET (UDS) - SERVER SOCKET CREATION, BIND AND LISTEN
 * ================================================================
 *
 * 1. WHAT IS A UNIX DOMAIN SOCKET?
 * --------------------------------
 * Unix Domain Sockets (UDS) provide inter-process communication
 * between processes running on the same machine.
 *
 * They communicate using local socket addresses instead of
 * IP addresses and port numbers.
 *
 * AF_UNIX  -> Unix Domain Socket address family.
 * SOCK_STREAM -> Connection-oriented, reliable byte stream.
 *
 *
 * 2. REQUIRED HEADER FILES
 * ------------------------
 *
 * #include <stdio.h>
 *     Provides printf() and perror().
 *
 * #include <stdlib.h>
 *     Provides general utility functions.
 *
 * #include <string.h>
 *     Provides memset() and strcpy().
 *
 * #include <sys/socket.h>
 *     Provides socket(), bind(), listen() and socket-related
 *     definitions.
 *
 * #include <sys/un.h>
 *     Provides the struct sockaddr_un definition.
 *
 * #include <unistd.h>
 *     Provides close() and unlink().
 *
 *
 * 3. SOCKET CREATION - socket()
 * -----------------------------
 *
 * Function prototype:
 *
 * int socket(int domain, int type, int protocol);
 *
 * Parameters:
 *
 * 1. domain:
 *    Specifies the communication domain/address family.
 *    AF_UNIX -> Unix Domain Socket.
 *    AF_INET -> IPv4.
 *    AF_INET6 -> IPv6.
 *
 * 2. type:
 *    Specifies the socket communication type.
 *    SOCK_STREAM -> Connection-oriented byte stream.
 *    SOCK_DGRAM  -> Datagram-based communication.
 *
 * 3. protocol:
 *    Specifies the protocol to use.
 *    0 -> Select the default protocol for the given
 *         domain and socket type.
 *
 * Example:
 *
 * server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
 *
 * Return:
 * Non-negative integer -> Success (socket file descriptor).
 * -1                    -> Failure.
 *
 * A file descriptor is a process-specific integer used to
 * refer to an open resource.
 *
 * Standard file descriptors:
 * 0 -> Standard input.
 * 1 -> Standard output.
 * 2 -> Standard error.
 *
 * A newly created socket commonly gets FD 3 when these
 * standard descriptors are already open.
 *
 *
 * 4. UNIX DOMAIN SOCKET ADDRESS STRUCTURE
 * ---------------------------------------
 *
 * Linux provides struct sockaddr_un through:
 *
 * #include <sys/un.h>
 *
 * Its conceptual definition is:
 *
 * struct sockaddr_un {
 *     sa_family_t sun_family;
 *     char sun_path[108];
 * };
 *
 * Note: The pathname array size is platform-dependent.
 *
 * Members:
 *
 * sun_family:
 * Specifies the socket address family.
 * For Unix Domain Sockets, use AF_UNIX.
 *
 * sun_path:
 * Stores the Unix Domain Socket pathname.
 *
 * Example:
 *
 * struct sockaddr_un server_addr;
 *
 * Here:
 * struct sockaddr_un -> System-defined structure type.
 * server_addr        -> Structure variable created by us.
 *
 * We do not need to define this structure ourselves.
 *
 *
 * 5. INITIALIZING THE ADDRESS STRUCTURE - memset()
 * ------------------------------------------------
 *
 * memset(&server_addr, 0, sizeof(server_addr));
 *
 * Function prototype:
 *
 * void *memset(void *ptr, int value, size_t num);
 *
 * Parameters:
 * 1. ptr   -> Starting address of memory.
 * 2. value -> Value used to initialize memory.
 * 3. num   -> Number of bytes to initialize.
 *
 * Purpose:
 * Initializes the entire server_addr structure with zeros.
 *
 * This avoids leaving uninitialized bytes in the structure.
 *
 *
 * 6. SETTING THE SOCKET ADDRESS FAMILY
 * ------------------------------------
 *
 * server_addr.sun_family = AF_UNIX;
 *
 * Specifies that the socket address belongs to the
 * Unix Domain Socket family.
 *
 *
 * 7. SETTING THE SOCKET PATHNAME - strcpy()
 * -----------------------------------------
 *
 * Example:
 *
 * #define SOCKET_PATH "/tmp/uds_listen_socket"
 *
 * strcpy(server_addr.sun_path, SOCKET_PATH);
 *
 * strcpy() copies the source string, including its
 * terminating null character, into the destination array.
 *
 * Destination -> server_addr.sun_path
 * Source      -> SOCKET_PATH
 *
 * The pathname is stored in the address structure.
 *
 * IMPORTANT:
 * Defining SOCKET_PATH or copying it into sun_path does
 * NOT create a socket file in the filesystem.
 *
 *
 * 8. REMOVING AN EXISTING SOCKET PATHNAME - unlink()
 * --------------------------------------------------
 *
 * unlink(SOCKET_PATH);
 *
 * Function prototype:
 *
 * int unlink(const char *pathname);
 *
 * Purpose:
 * Removes an existing filesystem pathname.
 *
 * Why is it called before bind()?
 *
 * A previous server execution may have terminated
 * unexpectedly without removing its socket pathname.
 *
 * In that case, a new bind() using the same pathname
 * may fail with EADDRINUSE.
 *
 * Therefore, an old stale socket pathname is removed
 * before binding a new socket.
 *
 * IMPORTANT:
 * unlink() does not close a socket file descriptor.
 * It removes a filesystem directory entry.
 *
 * Production code should verify that the pathname is
 * actually stale before removing it. Blindly unlinking
 * an active server's pathname can disrupt that server.
 *
 *
 * 9. BINDING THE SOCKET - bind()
 * ------------------------------
 *
 * Function prototype:
 *
 * int bind(int sockfd,
 *          const struct sockaddr *addr,
 *          socklen_t addrlen);
 *
 * Purpose:
 * Associates a socket with a local address.
 *
 * Parameters:
 *
 * 1. sockfd:
 *    Socket file descriptor returned by socket().
 *
 *    Example: server_fd
 *
 * 2. addr:
 *    Pointer to the socket address structure.
 *
 *    For UDS, we configure struct sockaddr_un.
 *
 *    Example:
 *    (struct sockaddr *)&server_addr
 *
 *    WHY TYPE CASTING?
 *
 *    bind() expects a pointer to struct sockaddr.
 *    But our address structure is struct sockaddr_un.
 *
 *    &server_addr:
 *    Gets the address of our sockaddr_un structure.
 *
 *    (struct sockaddr *):
 *    Converts the pointer to the type expected by bind().
 *
 *    This does not change the actual structure contents.
 *    It is a pointer type conversion.
 *
 * 3. addrlen:
 *    Specifies the size of the address structure in bytes.
 *
 *    Example:
 *    sizeof(server_addr)
 *
 *    sizeof() calculates the size of the structure.
 *
 * Example:
 *
 * bind(server_fd,
 *      (struct sockaddr *)&server_addr,
 *      sizeof(server_addr));
 *
 * After successful bind():
 * Linux associates the socket with the supplied pathname
 * and creates a filesystem socket entry.
 *
 * Example:
 * /tmp/uds_listen_socket
 *
 * Return:
 * 0  -> Success.
 * -1 -> Failure.
 *
 *
 * 10. LISTENING FOR CLIENT CONNECTIONS - listen()
 * -----------------------------------------------
 *
 * Function prototype:
 *
 * int listen(int sockfd, int backlog);
 *
 * Purpose:
 * Marks a connection-oriented socket as a passive socket
 * that is ready to accept incoming connection requests.
 *
 * Parameters:
 *
 * 1. sockfd:
 *    Server socket file descriptor.
 *
 * 2. backlog:
 *    Requested limit for the queue of pending connections.
 *
 *    Example:
 *    listen(server_fd, 5);
 *
 *    The operating system may cap this value.
 *
 * IMPORTANT:
 * listen() does not establish a client connection.
 *
 * accept() is used later to accept a pending connection.
 *
 * Return:
 * 0  -> Success.
 * -1 -> Failure.
 *
 *
 * 11. CLOSING THE SOCKET - close()
 * --------------------------------
 *
 * Function prototype:
 *
 * int close(int fd);
 *
 * Purpose:
 * Closes the socket file descriptor.
 *
 * Example:
 * close(server_fd);
 *
 * This releases the descriptor from the process.
 *
 * Closing the descriptor and removing the socket pathname
 * are two different operations.
 *
 *
 * 12. REMOVING THE SOCKET PATHNAME AFTER USE
 * ------------------------------------------
 *
 * unlink(SOCKET_PATH);
 *
 * Removes the socket pathname from the filesystem.
 *
 * This is cleanup after the server has finished using it.
 *
 * The socket pathname is created/associated during bind()
 * and removed using unlink().
 *
 *
 * 13. COMPLETE SERVER SOCKET CREATION FLOW
 * -----------------------------------------
 *
 * Step 1: socket()
 *         Creates a socket endpoint and returns its FD.
 *
 * Step 2: unlink()
 *         Removes an old stale pathname, if present.
 *
 * Step 3: memset()
 *         Initializes the address structure with zeros.
 *
 * Step 4: Set sun_family = AF_UNIX.
 *
 * Step 5: Copy the pathname into sun_path.
 *
 * Step 6: bind()
 *         Associates the socket with the pathname.
 *
 * Step 7: listen()
 *         Makes the server socket ready for connections.
 *
 * Step 8: close()
 *         Closes the socket descriptor.
 *
 * Step 9: unlink()
 *         Removes the socket pathname during cleanup.
 *
 *
 * 14. IMPORTANT DIFFERENCES
 * -------------------------
 *
 * socket() -> Creates a socket endpoint.
 *
 * bind()   -> Associates the socket with a local address.
 *
 * listen() -> Prepares the server socket for connections.
 *
 * accept() -> Accepts a client connection.
 *
 * close()  -> Closes a file descriptor.
 *
 * unlink() -> Removes a filesystem pathname.
 *
 * ================================================================
 */

