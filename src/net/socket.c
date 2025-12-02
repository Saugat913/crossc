#include "net/socket.h"
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#pragma comment(lib, "Ws2_32.lib")

typedef struct SocketImpl
{
    SOCKET _socket;
    struct addrinfo *address_info_result;
} *Socket;

// Socket Stream represent the specific connection socket
typedef struct SocketStreamImpl
{
    SOCKET _socket;
} *SocketStream;

int init_socket_lib()
{
    WSADATA wsaData;
    int iResult;
    iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0)
    {
        printf("WSAStartup Failed: %d\n", iResult);
        return 1;
    }
    return 0;
}

Socket create_socket(uint16_t port)
{
    int iResult;
    struct addrinfo *result = NULL, hints;
    ZeroMemory(&hints, sizeof(hints));

    hints.ai_family = AF_INET;       // IPv4
    hints.ai_socktype = SOCK_STREAM; // for tcp steam based protocol
    hints.ai_protocol = IPPROTO_TCP; // TCP protocol
    hints.ai_flags = AI_PASSIVE;     // tells getaddrinfo() to return a wildcard address (0.0.0.0 or ::) when you pass NULL as the hostname.

    char portStr[6];
    snprintf(portStr, sizeof(portStr), "%hu", port);

    iResult = getaddrinfo(NULL, portStr, &hints, &result);
    if (iResult != 0)
    {
        printf("getaddressinfo failed: %d\n", iResult);
        return NULL;
    }

    // result represent the linked list of available adresses but for now we will use first address value
    SOCKET listenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);

    if (listenSocket == INVALID_SOCKET)
    {
        printf("Error at socket(): %ld\n", WSAGetLastError());
        freeaddrinfo(result);
        return NULL;
    }

    Socket socket = (Socket)malloc(sizeof(struct SocketImpl));

    socket->_socket = listenSocket;
    socket->address_info_result = result;
    return socket;
}

int bind_socket(Socket socket)
{
    int iResult = bind(socket->_socket, socket->address_info_result->ai_addr, (int)socket->address_info_result->ai_addrlen);
    freeaddrinfo(socket->address_info_result);
    if (iResult == SOCKET_ERROR)
    {
        printf("bind failed with error: %d\n", WSAGetLastError());

        closesocket(socket->_socket);
        return 1;
    }
    return 0;
}

int listen_socket(Socket socket)
{
    int iResult = listen(socket->_socket, SOMAXCONN);
    if (iResult == SOCKET_ERROR)
    {
        printf("Listen failed with error: %ld\n", WSAGetLastError());
        closesocket(socket->_socket);
        WSACleanup();
        return 1;
    }
    return 0;
}

SocketStream accept_socket(Socket socket)
{
    SOCKET clientSocket = accept(socket->_socket, NULL, NULL);

    if (clientSocket == INVALID_SOCKET)
    {
        printf("accept failed: %d\n", WSAGetLastError());
        closesocket(socket->_socket);
        WSACleanup();
        return NULL;
    }

    SocketStream socketStream = (SocketStream)malloc(sizeof(struct SocketStreamImpl));

    socketStream->_socket = clientSocket;
    return socketStream;
}

SocketStream socket_stream_connect(char *address, uint16_t port)
{
    int iResult;
    struct addrinfo *result, hints;
    ZeroMemory(&hints, sizeof(hints));

    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    char portStr[6];
    snprintf(portStr, sizeof(portStr), "%hu", port);

    iResult = getaddrinfo(address, portStr, &hints, &result);

    if (iResult != 0)
    {
        printf("getaddrinfo failed : %d", iResult);
        return NULL;
    }

    SOCKET connectSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);

    if (connectSocket == INVALID_SOCKET)
    {
        printf("socket_stream_connect socket() failed: %d", WSAGetLastError());
        freeaddrinfo(result);
        return NULL;
    }

    iResult = connect(connectSocket, result->ai_addr, (int)result->ai_addrlen);
    if (iResult != 0)
    {
        printf("socket_stream_connect connect() failed : %d", iResult);
        closesocket(connectSocket);
        freeaddrinfo(result);
        return NULL;
    }

    SocketStream socketStream = (SocketStream)malloc(sizeof(struct SocketStreamImpl));
    socketStream->_socket = connectSocket;
    return socketStream;
}

int close_socket(Socket socket)
{
    closesocket(socket->_socket);
    if (socket->address_info_result != NULL)
    {
        free(socket->address_info_result);
    }

    free(socket);
    socket = NULL;
    return 0;
}

// Inspite of error the socket is closed
// Can ignore the status code totally
int close_socket_stream(SocketStream sockStream)
{
    int iResult = shutdown(sockStream->_socket, SD_SEND);
    if (iResult == SOCKET_ERROR)
    {
        printf("shutdown failed with error: %d\n", WSAGetLastError());
        closesocket(sockStream->_socket);
        free(sockStream);
        sockStream = NULL;
        return 1;
    }
    closesocket(sockStream->_socket);
    free(sockStream);
    sockStream = NULL;
    return 0;
}

void cleanup_socket_lib()
{
    WSACleanup();
}
