#ifndef _MIDDLEWARE_H
#define _MIDDLEWARE_H

#include "request.h"
#include "response.h"
#include "utils.h"

typedef struct middleware_ctx middleware_ctx;

typedef void (*next_func)(middleware_ctx*);

typedef int (*middleware_func)(http_request* req, http_response* res,
                               next_func next, middleware_ctx* ctx);

struct middleware_ctx {
  middleware_func* chain;
  int current_index;
  int total_count;
  int success;
  http_request* req;
  http_response* res;
};

typedef struct {
  int _len;
  int _cap;
  middleware_func* middlewares;
  Bool inherit;
} Middleware;

Middleware* new_middleware(void);
void free_middleware(Middleware* m);
int append_middleware(Middleware* m, middleware_func f);

#endif
