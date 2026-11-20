#ifndef _SOCKET_H
#define _SOCKET_H

#include <netinet/in.h>

int create_socket_modern(const char* port, int backlog);

// NOTE: old way of doing it
int create_socket(void);
void set_server_addr(struct sockaddr_in* serv_addr, int port);
int bind_server_socket(int s_fd, struct sockaddr_in addr);
int listen_server_socket(int s_fd, int max_conn);

/*WARN: EXAMPLE:
int create_old_socket(void) {
  int s_fd = create_socket();
  if (s_fd < 0) return -1;

  struct sockaddr_in addr = {0};
  set_server_addr(&addr, PORT);

  if (bind_server_socket(s_fd, addr) < 0) {
    close(s_fd);
    return -1;
  }

  // SOMAXCONN for max conns, but we can get away with 16. either way this is
  // the queue until the calls get accepted.
  if (listen_server_socket(s_fd, BACKLOG) < 0) {
    close(s_fd);
    return -1;
  }

  return s_fd;
}
*/

#endif  // _SOCKET_H
