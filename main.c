#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include "src/headers.h"
#include "src/http.h"
#include "src/request.h"
#include "src/socket.h"

#define PORT "8080"
#define BACKLOG 16
#define LOG_REQUEST 1

void log_req(http_request* r);

// TODO: listen to ctrl+c to close the s_fd;
int main(void) {
  int s_fd = create_socket_modern(PORT, BACKLOG);
  if (s_fd < 0) return EXIT_FAILURE;

  printf("Listening server to port %s \n\n", PORT);

  while (1) {
    int c_sckt = accept(s_fd, NULL, NULL);

    http_request* r = read_request(c_sckt);
    if (r == NULL) {
      close(c_sckt);
      continue;
    }

#if LOG_REQUEST
    log_req(r);
#endif

    free_request(r);
    close(c_sckt);
  }

  close(s_fd);
}

void log_req(http_request* r) {
  printf("method: %s\n", all_http_methods[r->request_line->method]);
  printf("path: %s\n", r->request_line->path);
  printf("version: %s\n", r->request_line->version);

  puts("\nheaders:");
  for (int i = 0; i < r->headers->length; i++) {
    header* h = r->headers->list[i];
    printf("- %s: %s\n", h->key, h->value);
  }

  printf("\nbody:\n");
  printf("%s\n", r->body->body);
}
