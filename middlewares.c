

#include <stdio.h>

#include "src/api.h"

void middleware_first(http_request* req, http_response* res) {
  (void)res;
  printf("This middleware is executed first %s\n", req->request_line->path);
}

void middleware_second(http_request* req, http_response* res) {
  (void)res;
  printf("This middleware is executed second %s\n", req->request_line->path);
}
