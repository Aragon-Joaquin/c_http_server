#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "controllers.h"
#include "src/api.h"
#include "src/mux.h"
#include "src/server.h"

#define PORT "8081"

int main(void) {
  // init
  CreoServer* r = new_server(PORT, NULL);
  if (r == NULL) {
    printf("Couldn't initialze the server\n");
    return EXIT_FAILURE;
  }

  // TODO: register middlewares
  // it prints from / > /health > /health/status
  // middleware(r, "/", middleware_second);
  // middleware(r, "/health", middleware_first);
  middleware(r, "/", logging_middleware);

  // TODO: register routes
  post(r, "/", post_root);
  get(r, "/health", get_health);
  get(r, "/health/status", get_health_status);

  // listen
  if (listen_server(r) == -1) printf("Server closed\n");

  free_server(r);
  return EXIT_SUCCESS;
}
