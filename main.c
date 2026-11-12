#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/poll.h>
#include <unistd.h>

#include "src/headers.h"
#include "src/http.h"
#include "src/request.h"
#include "src/socket.h"

#define PORT 8080
int main(void) {
  int s_fd = create_socket();
  if (s_fd < 0) return EXIT_FAILURE;

  struct sockaddr_in addr = {0};
  set_server_addr(&addr, PORT);

  if (bind_server_socket(s_fd, addr) < 0) {
    close(s_fd);
    return EXIT_FAILURE;
  }

  if (listen_server_socket(s_fd, SOMAXCONN) < 0) {
    close(s_fd);
    return EXIT_FAILURE;
  }

  printf("Listening server to port %d \n\n", PORT);

  while (1) {
    int c_sckt = accept(s_fd, NULL, NULL);

    http_request* r = read_request(c_sckt);
    if (r == NULL) {
      close(c_sckt);
      continue;
    }

    printf("method: %s\n", all_http_methods[r->request_line->method]);
    printf("path: %s\n", r->request_line->path);
    printf("version: %s\n", r->request_line->version);

    puts("\nheaders:");
    for (int i = 0; i < r->headers->length; i++) {
      header* h = r->headers->list[i];
      printf("- %s: %s\n", h->key, h->value);
    }

    printf("\nbody:");
    printf("%s\n", r->body->body);

    // const char* response =
    //     "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: "
    //     "13\r\n\r\nHello, World!";
    // send(c_sckt, response, strlen(response), 0);

    free_request(r);
    close(c_sckt);
  }

  close(s_fd);
}
