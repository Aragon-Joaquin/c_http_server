#ifndef _MIDDLEWARE_H
#define _MIDDLEWARE_H

#include "request.h"
#include "response.h"
#include "utils.h"

typedef void (*next_func)(void);

typedef int (*middleware_func)(http_request* req, http_response* res,
                               next_func next);

typedef struct {
  int _len;
  int _cap;
  middleware_func* middlewares;
  Bool inherit;
} Middleware;

typedef struct {
  middleware_func* chain;
  int current_index;
  int total_count;
  http_request* req;
  http_response* res;
} middleware_ctx;

Middleware* new_middleware(void);
void free_middleware(Middleware* m);
int append_middleware(Middleware* m, middleware_func f);

#endif
