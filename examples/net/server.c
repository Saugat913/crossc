#include "net/socket.h"
#include <stdint.h>
#include <stdio.h>

int main()
{

    // Initialize socket library
    if (init_socket_lib() != 0)
    {
        printf("Failed to initialize socket library\n");
        return 1;
    }

    // Create socket
    uint16_t port = 8080; // Choose a port number
    Socket serverSocket = create_socket(port);

    if (serverSocket == NULL)
    {
        printf("Failed to create socket\n");
        cleanup_socket_lib();
        return 1;
    }

    // Bind socket
    if (bind_socket(serverSocket) != 0)
    {
        printf("Failed to bind socket\n");
        if (serverSocket != NULL)
        {
            close_socket(serverSocket);
        }
        cleanup_socket_lib();
        return 1;
    }

    // Listen for connections
    if (listen_socket(serverSocket) != 0)
    {
        printf("Failed to listen on socket\n");
        if (serverSocket != NULL)
        {
            close_socket(serverSocket);
        }
        cleanup_socket_lib();
        return 1;
    }

    // Accept one connection
    printf("Waiting for a connection...\n");
    SocketStream clientStream = accept_socket(serverSocket);
    if (clientStream == NULL)
    {
        printf("Failed to accept connection\n");
        if (serverSocket != NULL)
        {
            close_socket(serverSocket);
        }
        cleanup_socket_lib();
        return 1;
    }
    printf("Connection accepted successfully\n");

    // Clean up
    close_socket(serverSocket);
    close_socket_stream(clientStream);
    cleanup_socket_lib();

    return 0;
}
