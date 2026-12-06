

#include <stdio.h>

#include "src/api.h"

int middleware_first(Request* req, ResponseWriter* res, Next n,
                     CreoContext* ctx) {
  (void)res;
  printf("This middleware is executed first %s\n", req->request_line->path);
  n(ctx);
  return 1;
}

int middleware_second(Request* req, ResponseWriter* res, Next n,
                      CreoContext* ctx) {
  (void)res;
  printf("This middleware is executed second %s\n", req->request_line->path);
  n(ctx);
  return 1;
}
