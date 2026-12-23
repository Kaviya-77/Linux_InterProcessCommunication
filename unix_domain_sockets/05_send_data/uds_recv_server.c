
/*
 * TOPIC: UNIX DOMAIN SOCKET - SERVER RECEIVING DATA USING recv()
 *
 * OBJECTIVE:
 * Receive data sent by a client through a Unix Domain Stream Socket.
 *
 * COMMUNICATION FLOW:
 * Client (send())  --->  Server (recv())
 *
 * SERVER EXECUTION FLOW:
 *
 * 1. socket()
 *    - Creates a socket endpoint.
 *    - AF_UNIX specifies Unix Domain Socket communication.
 *    - SOCK_STREAM provides connection-oriented, reliable,
 *      bidirectional byte-stream communication.
 *
 * 2. unlink(SOCKET_PATH)
 *    - Removes an existing socket pathname before binding.
 *    - Prevents bind() from failing because of an old socket file.
 *
 * 3. bind()
 *    - Associates the server socket with a filesystem pathname.
 *    - Makes the socket address available to clients.
 *
 * 4. listen()
 *    - Marks the server socket as a passive listening socket.
 *    - Waits for incoming client connection requests.
 *    - Backlog specifies the maximum pending connection queue.
 *
 * 5. accept()
 *    - Accepts an incoming client connection.
 *    - Returns a NEW socket file descriptor for communication.
 *    - The original server socket continues listening.
 *
 * 6. recv()
 *    - Receives data from the connected client socket.
 *    - Syntax:
 *      recv(socket_fd, buffer, buffer_size, flags);
 *
 *    - socket_fd   : Connected client socket descriptor.
 *    - buffer      : Memory location to store received data.
 *    - buffer_size : Maximum number of bytes to receive.
 *    - flags       : 0 means no special flags.
 *
 *    RETURN VALUES:
 *    - Positive value : Number of bytes received.
 *    - Zero            : Client performed an orderly shutdown.
 *    - Negative value  : Error occurred (-1).
 *
 * 7. Null Termination:
 *    - recv() receives raw bytes, not automatically a C string.
 *    - Add '\0' after the received data to print it as a string.
 *
 * 8. close()
 *    - Closes the connected client socket and server socket.
 *
 * 9. unlink()
 *    - Removes the Unix Domain Socket pathname from the filesystem.
 *
 * IMPORTANT CONCEPTS:
 *
 * - send() is used to transmit data through a socket.
 * - recv() is used to receive data through a socket.
 * - Both send() and recv() work on connected sockets.
 * - SOCK_STREAM provides a byte stream, not message boundaries.
 * - One send() does not guarantee one corresponding recv().
 * - recv() is blocking by default when no data is available.
 * - accept() returns a separate socket FD for client communication.
 *
 * FILE DESCRIPTORS:
 * server_fd : Listening socket descriptor.
 * client_fd : Connected client socket descriptor.
 *
 * NOTE:
 * The server must be running before the client calls connect().
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/tmp/uds_send_socket"
#define BUFFER_SIZE 1024

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_un server_addr;
    char buffer[BUFFER_SIZE];

    // Step 1: Create server socket
    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    printf("Server socket created successfully!\n");

    // Remove any old socket file
    unlink(SOCKET_PATH);

    // Step 2: Initialize server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strncpy(server_addr.sun_path, SOCKET_PATH,
            sizeof(server_addr.sun_path) - 1);

    // Step 3: Bind socket to pathname
    if (bind(server_fd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) == -1)
    {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server socket bound successfully!\n");

    // Step 4: Listen for client connections
    if (listen(server_fd, 5) == -1)
    {
        perror("Listen failed");
        close(server_fd);
        unlink(SOCKET_PATH);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening...\n");

    // Step 5: Accept client connection
    client_fd = accept(server_fd, NULL, NULL);

    if (client_fd == -1)
    {
        perror("Accept failed");
        close(server_fd);
        unlink(SOCKET_PATH);
        exit(EXIT_FAILURE);
    }

    printf("Client connected successfully!\n");

    // Step 6: Receive data from client
    memset(buffer, 0, sizeof(buffer));

    ssize_t bytes_received = recv(client_fd, buffer,
                                  sizeof(buffer) - 1, 0);

    if (bytes_received == -1)
    {
        perror("Receive failed");
    }
    else if (bytes_received == 0)
    {
        printf("Client disconnected without sending data.\n");
    }
    else
    {
        buffer[bytes_received] = '\0';

        printf("Server received: %s\n", buffer);
        printf("Bytes received: %zd\n", bytes_received);
    }

    // Step 7: Close sockets
    close(client_fd);
    close(server_fd);

    // Remove socket pathname
    unlink(SOCKET_PATH);

    printf("Server sockets closed successfully!\n");

    return 0;
}

/*
Output:
kaviya_k@LAPTOP-BQC6TG5R:~/linux_ipc_in_c/unix_domain_sockets/05_send_data$ ./uds_recv_server
Server socket created successfully!
Server socket bound successfully!
Server is listening...
Client connected successfully!
Server received: Hello Server!
Bytes received: 13
Server sockets closed successfully!
*/