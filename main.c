#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <sys/poll.h>
#include <unistd.h>

#include "src/socket.h"

int main(void) {
  int s_fd = create_socket();
  if (s_fd < 0) return EXIT_FAILURE;

  struct sockaddr_in addr = {0};
  set_server_addr(&addr, 8080);

  if (bind_server_socket(s_fd, addr) < 0) {
    close(s_fd);
    return EXIT_FAILURE;
  }

  if (listen_server_socket(s_fd, SOMAXCONN) < 0) {
    close(s_fd);
    return EXIT_FAILURE;
  }

  while (1) {
    int c_sckt = accept(s_fd, NULL, NULL);

    const char* response =
        "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello, World!";
    send(c_sckt, response, strlen(response), 0);

    close(c_sckt);
  }

  close(s_fd);
}
