#ifndef _SOCKET_H
#define _SOCKET_H

int create_socket();
void set_server_addr(struct sockaddr_in* serv_addr, int port);

int bind_server_socket(int s_fd, struct sockaddr_in addr);

int listen_server_socket(int s_fd, int max_conn);

#endif  // _SOCKET_H
