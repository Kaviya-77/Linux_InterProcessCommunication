/*
 * PRACTICAL 07: SEND DATA FROM CLIENT TO SERVER
 *
 * 1. send() is used to transmit data through a connected socket.
 *
 * 2. Both client and server can use send().
 *
 * 3. Syntax:
 *    send(sockfd, buffer, length, flags);
 *
 * 4. sockfd:
 *    Connected socket file descriptor.
 *
 * 5. buffer:
 *    Address of the data to be transmitted.
 *
 * 6. length:
 *    Number of bytes to transmit.
 *
 * 7. flags:
 *    Special options. Use 0 for normal operation.
 *
 * 8. Return value:
 *    Positive value -> Number of bytes sent.
 *    -1             -> Error.
 *
 * 9. send() may send fewer bytes than requested.
 *
 * 10. Successful send() does not guarantee that the
 *     receiver has processed the data.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/tmp/uds_send_socket"

int main()
{
    int client_fd;
    struct sockaddr_un server_addr;

    // Create client socket
    client_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    if (client_fd == -1)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    printf("Client socket created successfully!\n");

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, SOCKET_PATH);

    // Connect to server
    if (connect(client_fd, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) == -1)
    {
        perror("Connection failed");
        close(client_fd);
        exit(EXIT_FAILURE);
    }

    printf("Client connected to server successfully!\n");

    // Message to send
    char message[] = "Hello Server!";

    // Send message to server
    ssize_t bytes_sent = send(client_fd, message,
                              strlen(message), 0);

    if (bytes_sent == -1)
    {
        perror("Send failed");
        close(client_fd);
        exit(EXIT_FAILURE);
    }

    printf("Client: Message sent successfully!\n");
    printf("Client: Bytes sent = %zd\n", bytes_sent);

    // Close client socket
    close(client_fd);

    printf("Client socket closed successfully!\n");

    return 0;
}

/*
Output:
kaviya_k@LAPTOP-BQC6TG5R:~/linux_ipc_in_c/unix_domain_sockets/05_send_data$ ./uds_send_client
Client socket created successfully!
Client connected to server successfully!
Client: Message sent successfully!
Client: Bytes sent = 13
Client socket closed successfully!
*/
