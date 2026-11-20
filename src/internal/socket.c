#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

#include "utils.h"

inline static int socket_opts(int s_fd) {
  // reuse port
  int reuse = 1;
  if (setsockopt(s_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
    print_error("SO_REUSEADDR failed");
    return -1;
  }

  return 0;
}

// NOTE: required _POSIX_C_VERSION >2001
int create_socket_modern(const char* port, int backlog) {
  struct addrinfo hints, *res;

  memset(&hints, 0, sizeof hints);
  hints.ai_family = AF_INET;  // AF_UNSPEC == uses IPv4 or IPv6
  hints.ai_socktype = SOCK_STREAM;
  hints.ai_flags = AI_PASSIVE;  // fill in my IP for me if node == NULL

  if (getaddrinfo(NULL, port, &hints, &res) != 0) {
    print_error("modern socket failed at getting addr info");
    return -1;
  }

  struct addrinfo* p;
  int sockfd;

  for (p = res; p != NULL; p = p->ai_next) {
    sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
    if (sockfd == -1) {
      print_error("socket -1");
      continue;
    }

    if (socket_opts(sockfd) != 0) return -1;

    if (bind(sockfd, res->ai_addr, res->ai_addrlen) != 0) {
      print_error("couldn't bind to the socket_fd to the address");
      return -1;
    }

    break;
  }

  if (p == NULL) {
    print_error("failed to bind");
    return -1;
  }

  if (listen(sockfd, backlog) != 0) {
    print_error("failed while trying to listening on the port");
    return -1;
  }

  freeaddrinfo(res);
  return sockfd;
}

// NOTE: old way
int create_socket(void) {
  int s_fd = socket(AF_INET, SOCK_STREAM, PF_INET);
  if (s_fd < 0) {
    print_error("socket failed at opening with file descriptor");
    return -1;
  }

  if (socket_opts(s_fd) != 0) return -1;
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
