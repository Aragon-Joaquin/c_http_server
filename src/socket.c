#include <netinet/in.h>
#include <sys/socket.h>

#include "utils.h"

int create_socket(void) {
  int s_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (s_fd < 0) {
    print_error("socket failed at opening with file descriptor");
    return -1;
  }

  int reuse = 1;
  if (setsockopt(s_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
    print_error("SO_REUSEADDR failed");
    return -1;
  }

  return s_fd;
}

void set_server_addr(struct sockaddr_in* serv_addr, int port) {
  serv_addr->sin_family = AF_INET;
  serv_addr->sin_port = htons(port);
  serv_addr->sin_addr.s_addr = INADDR_ANY;
}

int bind_server_socket(int s_fd, struct sockaddr_in addr) {
  if (bind(s_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
    print_error("couldn't bind to the socket_fd to the address");
    return -1;
  }

  return 0;
}

int listen_server_socket(int s_fd, int max_conn) {
  if (listen(s_fd, max_conn) < 0) {
    print_error("failed while trying to listening on the port");
    return -1;
  }

  return 0;
}
