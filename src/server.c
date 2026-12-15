#include "server.h"

#include <assert.h>
#include <netinet/in.h>
#include <signal.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include "api.h"
#include "internal/body.h"
#include "internal/headers.h"
#include "internal/http.h"
#include "internal/pool.h"
#include "internal/request.h"
#include "internal/response.h"
#include "internal/routes.h"
#include "internal/socket.h"
#include "internal/utils.h"

__attribute__((unused)) static void log_req(Request* r) {
  const char* m = get_http_method(r->request_line->method);
  printf("method: %s\n", m);
  printf("path: %s\n", r->request_line->path);
  printf("version: %s\n", r->request_line->version);

  puts("\nheaders:");
  for (int i = 0; i < r->headers->unknown->length; i++) {
    header* h = r->headers->unknown->list[i];
    printf("- %s: %s\n", h->key, h->value);
  }

  for (int i = 0; i < UNKNOWN; i++) {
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

static volatile sig_atomic_t keep_running = 1;

void handle_sigint(int sig) {
  (void)sig;
  keep_running = 0;
}

CreoServer* new_server(const char* port, creo_opts* opts) {
  if (port == NULL) {
    port = DEF_PORT;
    printf("PORT is null. Fallback to %s \n", DEF_PORT);
  }

  int s_fd = create_socket_modern(port, BACKLOG);
  if (s_fd < 0) return NULL;

  CreoServer* s = malloc(sizeof(CreoServer));
  if (s == NULL) {
    if (s_fd >= 0) close(s_fd);
    return NULL;
  }

  route_node* n = create_node("/", NULL);
  if (n == NULL) {
    if (s_fd >= 0) close(s_fd);
    free(s);
    return NULL;
  }

  creo_opts default_opts = {.listen_signals = OPT_TRUE};
  s->opts = &default_opts;

  if (opts) {
#define OPT_OR(field) \
  if (opts->field) s->opts->field = opts->field

    OPT_OR(listen_signals);
#undef OPT_OR
  }

  s->_port = port;
  s->_fd = s_fd;
  s->root = n;
  s->connections = new_conn_pool();

  assert(s->connections != NULL &&
         "Not enough ram to allocate the connecitons");

  return s;
}

inline static void empty_route(__attribute__((unused)) Request* _,
                               ResponseWriter* res) {
  char* message = "Route not found";
  res->code = NOT_FOUND;
  body_concat(res->body, message, strlen(message));
  header_add(res->headers, "Content-Length", "15");
  header_add(res->headers, "Content-Type", "text/plain");
}

int listen_server(CreoServer* s) {
  // register signal
  if (signal(SIGINT, handle_sigint) == SIG_ERR) {
    perror("Unable to catch SIGINT");
    return -1;
  }

  printf("Listening server to port %s \n\n", s->_port);
  puts("Ctrl+C to stop the server");

  while (keep_running) {
    struct sockaddr_storage client_addr;
    socklen_t addr_len = sizeof(client_addr);

    int c_sckt = accept(s->_fd, (struct sockaddr*)&client_addr, &addr_len);

    Connection* c = client_add(s->connections, c_sckt);
    if (c == NULL) {
      if (c_sckt >= 0) close(c_sckt);
      continue;
    }

    Request* req = read_request(c_sckt);
    if (req == NULL) {
      if (c_sckt >= 0) close(c_sckt);
      continue;
    }

    if (request_add_client_fields(req, c_sckt, client_addr) != 0) {
      if (c_sckt >= 0) close(c_sckt);
      free_request(req);
      continue;
    }

#if DEV_MODE
    log_req(req);
#endif

    ResponseWriter* res = response_new();
    if (res == NULL) {
      if (c_sckt >= 0) close(c_sckt);
      free_request(req);
      continue;
    }

    route_node* n = search_node(s->root, req->request_line->path);
    if (n == NULL) {
      empty_route(req, res);
      goto clean;
    }

    CreoFunc func = n->funcs[req->request_line->method];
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

    header* h = get_header(res->headers->known, CONNECTION);
    if (!h || strncmp(h->value, KEEP_ALIVE_STR, KEEP_ALIVE_LEN) != 0)
      client_remove(s->connections, c_sckt);
    else
      c->keep_alive = TRUE;

    free_request(req);
    free_response(res);

#if DEV_MODE
    // execute once
    break;
#endif
  }

  return -1;
}

// NOTE: ROUTING
// void get(CreoServer* s, const char* pattern, http_func func) {}

void free_server(CreoServer* s) {
  if (s == NULL) return;
  // free(s->_port);
  if (s->_fd >= 0) close(s->_fd);
  free_node(s->root);
  free_connections(s->connections);
  free(s);
}
