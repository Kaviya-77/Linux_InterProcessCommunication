#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_PATH "/tmp/uds_listen_socket"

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

    // Remove an existing socket pathname, if present
    unlink(SOCKET_PATH);

    // Configure socket address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, SOCKET_PATH);

    // Bind socket to pathname
    if (bind(server_fd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) == -1)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    printf("Socket bound successfully!\n");

    // Listen for incoming client connections
    if (listen(server_fd, 5) == -1)  //listen(server_fd, backlog) here backlog Specifies the requested maximum length of the queue for pending client connection requests.
    {
        perror("listen");
        close(server_fd);
        unlink(SOCKET_PATH);
        return 1;
    }

    printf("Server is listening for client connections...\n");
    printf("Socket path: %s\n", SOCKET_PATH);

    // Close socket
    close(server_fd);

    // Remove socket pathname
    unlink(SOCKET_PATH);

    printf("Socket closed and pathname removed.\n");

    return 0;
}


/*
 * ================================================================
 * PRACTICAL 03: LISTEN ON A UNIX DOMAIN SOCKET SERVER
 * ================================================================
 *
 * OBJECTIVE:
 * Create a Unix Domain Socket, bind it to a pathname and
 * prepare it to accept incoming client connection requests
 * using the listen() system call.
 *
 *
 * 1. WHAT IS listen()?
 * --------------------
 *
 * listen() is a socket system call used by a server to mark
 * a connection-oriented socket as a passive socket.
 *
 * It prepares the server socket to receive incoming
 * client connection requests.
 *
 * Header file:
 * #include <sys/socket.h>
 *
 * Function prototype:
 *
 * int listen(int sockfd, int backlog);
 *
 *
 * 2. PARAMETERS OF listen()
 * -------------------------
 *
 * 1. sockfd:
 *    Server socket file descriptor.
 *
 *    It is returned by the socket() system call.
 *
 * 2. backlog:
 *    Specifies the requested maximum length of the queue
 *    for pending client connection requests.
 *
 *    Example:
 *    listen(server_fd, 5);
 *
 *    Here, 5 is the backlog value.
 *
 *    It represents the requested pending connection
 *    queue limit, not the total number of clients
 *    the server can handle.
 *
 *    The operating system may cap the backlog value.
 *
 *
 * 3. RETURN VALUE OF listen()
 * ---------------------------
 *
 * 0  -> Success.
 * -1 -> Failure.
 *
 * On failure, errno indicates the reason.
 *
 * Example:
 *
 * if (listen(server_fd, 5) == -1)
 * {
 *     perror("listen");
 *     close(server_fd);
 *     unlink(SOCKET_PATH);
 *     return 1;
 * }
 *
 *
 * 4. WHAT IS BACKLOG?
 * -------------------
 *
 * Backlog specifies the requested limit for pending
 * connection requests waiting to be accepted.
 *
 * Example:
 *
 * listen(server_fd, 5);
 *
 * If multiple clients request connections while the
 * server has not yet accepted them, their requests
 * can wait in the pending connection queue.
 *
 * IMPORTANT:
 *
 * Backlog does NOT mean that the server can communicate
 * with only 5 clients.
 *
 * It controls the requested pending connection queue limit.
 *
 * The actual queue behavior and limit depend on the
 * operating system.
 *
 *
 * 5. WHAT HAPPENS AFTER listen()?
 * -------------------------------
 *
 * After listen() succeeds:
 *
 * - The server socket is ready to receive connection requests.
 * - Clients can request connections using connect().
 * - Pending connections can be retrieved using accept().
 *
 * IMPORTANT:
 *
 * listen() does not itself accept a client connection.
 *
 *
 * 6. DIFFERENCE BETWEEN listen() AND accept()
 * --------------------------------------------
 *
 * listen():
 * - Prepares the server socket for incoming connections.
 * - Specifies the requested pending connection queue limit.
 * - Does not establish a communication socket for a client.
 *
 * accept():
 * - Accepts a pending client connection.
 * - Returns a NEW socket file descriptor.
 * - The new descriptor is used for communication with
 *   the connected client.
 *
 * Function prototype:
 *
 * int accept(int sockfd,
 *            struct sockaddr *addr,
 *            socklen_t *addrlen);
 *
 * Parameters:
 *
 * 1. sockfd:
 *    Listening server socket file descriptor.
 *
 * 2. addr:
 *    Optional pointer to store the client's address.
 *    NULL can be passed if the address is not required.
 *
 * 3. addrlen:
 *    Pointer to the size of the address structure.
 *    NULL can be passed when addr is NULL.
 *
 * Return:
 * Non-negative integer -> New connected socket FD.
 * -1                    -> Failure.
 *
 *
 * 7. LISTENING FD VS CLIENT FD
 * ----------------------------
 *
 * Example:
 *
 * int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
 *
 * listen(server_fd, 5);
 *
 * int client_fd = accept(server_fd, NULL, NULL);
 *
 * Suppose:
 *
 * server_fd = 3
 * client_fd = 4
 *
 * FD 3 -> Listening socket.
 * FD 4 -> Connected client communication socket.
 *
 * IMPORTANT:
 *
 * accept() does not replace server_fd.
 *
 * The original listening socket remains available to
 * accept additional client connections.
 *
 *
 * 8. COMPLETE SERVER SOCKET FLOW
 * ------------------------------
 *
 * 1. socket()
 *    Creates a socket endpoint and returns a socket FD.
 *
 * 2. unlink()
 *    Removes an old stale socket pathname, if present.
 *
 * 3. memset()
 *    Initializes the socket address structure.
 *
 * 4. Configure sun_family and sun_path.
 *
 * 5. bind()
 *    Associates the socket with the local pathname.
 *
 * 6. listen()
 *    Prepares the server socket to receive connection requests.
 *
 * 7. accept()
 *    Accepts a pending client connection.
 *
 * 8. read()/write()
 *    Used for communication between server and client.
 *
 * 9. close()
 *    Closes the socket file descriptors.
 *
 * 10. unlink()
 *     Removes the socket pathname during cleanup.
 *
 *
 * 9. IMPORTANT DIFFERENCES
 * ------------------------
 *
 * socket()  -> Creates a socket endpoint.
 *
 * bind()    -> Assigns a local address to the socket.
 *
 * listen()  -> Prepares the server to receive connections.
 *
 * connect() -> Client requests a connection to the server.
 *
 * accept()  -> Server accepts a pending client connection.
 *
 * close()   -> Closes a file descriptor.
 *
 * unlink()  -> Removes a filesystem pathname.
 *
 * ================================================================
 */
/*
Output:
Socket created successfully!
Socket bound successfully!
Server is listening for client connections...
Socket path: /tmp/uds_listen_socket
Socket closed and pathname removed.
*/
