#ifndef _MIDDLEWARE_H
#define _MIDDLEWARE_H

#include "request.h"
#include "response.h"
#include "utils.h"

typedef struct CreoContext CreoContext;

typedef void (*Next)(CreoContext*);

typedef void (*MiddlewareFunc)(Request* req, ResponseWriter* res, Next next,
                               CreoContext* ctx);

#define MAX_DATA_CONTEXT 64

struct CreoContext {
  MiddlewareFunc* chain;
  int current_index;
  int total_count;
  int success;
  Request* req;
  ResponseWriter* res;

  void* _data[MAX_DATA_CONTEXT];
  int _data_len;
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
int context_add(CreoContext* c, void* d);
void context_delete(CreoContext* c, int id);
void* context_get(CreoContext* c, int id);

#endif
