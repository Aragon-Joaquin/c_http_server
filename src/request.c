#include "request.h"

#include <stdlib.h>
#include <sys/time.h>

static void read_client_data(http_request* r) {
  struct timeval timeout;
  timeout.tv_sec = 0;
  timeout.tv_usec = 100;
}

// NOTE: public
http_request* new() {
  http_request* r = malloc(sizeof(http_request));
  return r;
}
