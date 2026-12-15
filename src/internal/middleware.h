#ifndef _MIDDLEWARE_H
#define _MIDDLEWARE_H

#include "request.h"
#include "response.h"
#include "utils.h"

typedef struct CreoContext CreoContext;

typedef void (*Next)(CreoContext*);

typedef void (*MiddlewareFunc)(Request* req, ResponseWriter* res, Next next,
                               CreoContext* ctx);

struct CreoContext {
  MiddlewareFunc* chain;
  int current_index;
  int total_count;
  int success;
  Request* req;
  ResponseWriter* res;
};

typedef struct {
  int _len;
  int _cap;
  MiddlewareFunc* middlewares;
  Bool inherit;
} Middleware;

Middleware* new_middleware(void);
void free_middleware(Middleware* m);
int append_middleware(Middleware* m, MiddlewareFunc f);

#endif
