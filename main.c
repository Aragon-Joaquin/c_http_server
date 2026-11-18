#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "src/internal/body.h"
#include "src/internal/headers.h"
#include "src/mux.h"
#include "src/server.h"

#define PORT "8080"

static void post_response(http_request* _, http_response* res) {
  char* message = "Hello, World!";
  body_concat(res->body, message, strlen(message));
  header_add(res->headers, "Content-Length", "13");
  header_add(res->headers, "Content-Type", "text/plain");
}

int main(void) {
  // init
  creo_server* r = new_server(PORT, NULL);
  if (r == NULL) {
    printf("Couldn't initialze the server\n");
    return EXIT_FAILURE;
  }

  // TODO: register middlewares

  // TODO: register routes
  post(r, "/", post_response);

  // listen
  if (listen_server(r) == -1) printf("Server closed\n");

  free_server(r);
  return EXIT_SUCCESS;
}
