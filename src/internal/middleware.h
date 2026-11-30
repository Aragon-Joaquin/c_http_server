#ifndef _MIDDLEWARE_H
#define _MIDDLEWARE_H

#include "../api.h"
#include "utils.h"

typedef struct {
  int _len;
  int _cap;
  http_func* middlewares;
  Bool inherit;
} Middleware;

Middleware* new_middleware(void);
void free_middleware(Middleware* m);
int append_middleware(Middleware* m, http_func f);

#endif
