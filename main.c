#include <stdio.h>
#include <stdlib.h>

#include "src/server.h"

#define PORT "8080"

int main(void) {
  // init
  creo_server* s = new_server(PORT, NULL);
  if (s == NULL) {
    printf("Couldn't initialze the server\n");
    return EXIT_FAILURE;
  }

  // TODO: register middlewares

  // TODO: register routes

  // listen
  if (listen_server(s) == -1) printf("Server closed\n");

  free_server(s);
  return EXIT_SUCCESS;
}
