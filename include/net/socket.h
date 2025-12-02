#ifndef _CROSS_NET_SOCKET_H_
#define _CROSS_NET_SOCKET_H_

#include <stdint.h>

typedef struct SocketImpl *Socket;

typedef struct SocketStreamImpl *SocketStream;

int init_socket_lib();
void cleanup_socket_lib();

Socket create_socket(uint16_t port);
int bind_socket(Socket socket);
int listen_socket(Socket socket);
SocketStream accept_socket(Socket socket);
int close_socket(Socket socket);

SocketStream socket_stream_connect(char *address, uint16_t port);
int close_socket_stream(SocketStream sockStream);

#endif
