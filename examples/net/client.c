#include "net/socket.h"
#include <stdio.h>

int main()
{
    // Initialize socket library
    if (init_socket_lib() != 0)
    {
        printf("Failed to initialize socket library\n");
        return 1;
    }

    // Connect to server
    char *serverAddress = "127.0.0.1"; // localhost
    uint16_t port = 8080;              // Same port as server

    printf("Connecting to server at %s:%d...\n", serverAddress, port);

    SocketStream clientStream = socket_stream_connect(serverAddress, port);
    if (clientStream == NULL)
    {
        printf("Failed to connect to server\n");
        cleanup_socket_lib();
        return 1;
    }
    printf("Connected to server successfully\n");

    close_socket_stream(clientStream);
    cleanup_socket_lib();
    return 0;
}
