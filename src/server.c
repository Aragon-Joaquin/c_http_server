#include "server.h"

#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include "internal/body.h"
#include "internal/headers.h"
#include "internal/http.h"
#include "internal/request.h"
#include "internal/response.h"
#include "internal/routes.h"
#include "internal/socket.h"

__attribute__((unused)) static void log_req(http_request* r) {
  const char* m = get_http_method(r->request_line->method);
  printf("method: %s\n", m);
  printf("path: %s\n", r->request_line->path);
  printf("version: %s\n", r->request_line->version);

  puts("\nheaders:");
  for (int i = 0; i < r->headers->unknown->length; i++) {
    header* h = r->headers->unknown->list[i];
    printf("- %s: %s\n", h->key, h->value);
  }

  for (int i = 0; i < Unknown; i++) {
    header* h = r->headers->known[i];
    if (h == NULL) continue;
    printf("- %s: %s\n", h->key, h->value);
  }

  printf("\nbody:\n");
  printf("%s\n", r->body->body);
}

#define DEV_MODE 0
#define DEF_PORT "8080"
#define BACKLOG 16

// TODO: listen to ctrl+c to close the s_fd;
creo_server* new_server(const char* port) {
  if (port == NULL) {
    port = DEF_PORT;
    printf("PORT is null. Fallback to %s \n", DEF_PORT);
  }

  int s_fd = create_socket_modern(port, BACKLOG);
  if (s_fd < 0) return NULL;

  creo_server* s = malloc(sizeof(creo_server));
  if (s == NULL) {
    close(s_fd);
    return NULL;
  }

  route_node* n = create_node("/", NULL);
  if (n == NULL) {
    free(s);
    close(s_fd);
    return NULL;
  }

  s->_port = port;
  s->_fd = s_fd;
  s->root = n;

  return s;
}

inline static void empty_route(__attribute__((unused)) http_request* _,
                               http_response* res) {
  char* message = "Route not found";
  res->code = NOT_FOUND;
  body_concat(res->body, message, strlen(message));
  header_add(res->headers, "Content-Length", "15");
  header_add(res->headers, "Content-Type", "text/plain");
}

int listen_server(creo_server* s) {
  printf("Listening server to port %s \n\n", s->_port);

  while (1) {
    int c_sckt = accept(s->_fd, NULL, NULL);

    http_request* req = read_request(c_sckt);
    if (req == NULL) {
      close(c_sckt);
      continue;
    }

#if DEV_MODE
    log_req(req);
#endif

    http_response* res = response_new();
    if (res == NULL) {
      free_request(req);
      close(c_sckt);
      continue;
    }

    route_node* n = search_node(s->root, req->request_line->path);
    if (n == NULL) {
      empty_route(req, res);
      goto clean;
    }

    http_func func = n->funcs[req->request_line->method];
    if (func == NULL) {
      empty_route(req, res);
      goto clean;
    }

    if (execute_middlewares(n, req, res) < 0)
      printf("Error occured on Middlewares execution\n");
    else
      func(req, res);

  clean:
    response_send(res, c_sckt);
    free_request(req);
    free_response(res);
    close(c_sckt);

#if DEV_MODE
    // execute once
    break;
#endif
  }

  return -1;
}

// NOTE: ROUTING
// void get(creo_server* s, const char* pattern, http_func func) {}

void free_server(creo_server* s) {
  if (s == NULL) return;
  // free(s->_port);
  close(s->_fd);
  free_node(s->root);
  free(s);
}
