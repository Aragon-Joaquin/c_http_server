#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "controllers.h"
#include "middlewares.h"
#include "src/mux.h"
#include "src/server.h"

#define PORT "8081"

int main(void) {
  // init
  creo_server* r = new_server(PORT);
  if (r == NULL) {
    printf("Couldn't initialze the server\n");
    return EXIT_FAILURE;
  }

  // TODO: register middlewares

  // it prints from /health/status > /health > /
  middleware(r, "/health", middleware_first);
  middleware(r, "/", middleware_second);

  // TODO: register routes
  post(r, "/", post_root);
  get(r, "/health", get_health);
  get(r, "/health/status", get_health_status);

  // listen
  if (listen_server(r) == -1) printf("Server closed\n");

  free_server(r);
  return EXIT_SUCCESS;
}
