#ifndef _SOCKET_H
#define _SOCKET_H

#include <netinet/in.h>

int create_socket_modern(const char* port, int backlog);

// NOTE: old way of doing it
int create_socket(void);
void set_server_addr(struct sockaddr_in* serv_addr, int port);
int bind_server_socket(int s_fd, struct sockaddr_in addr);
int listen_server_socket(int s_fd, int max_conn);

#endif  // _SOCKET_H
