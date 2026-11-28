
#include "middleware.h"

#include <stdlib.h>
#include <unistd.h>

#include "utils.h"

#define DEF_MIDDLEWARE_SIZE 3

Middleware* new_middleware() {
  Middleware* m = malloc(sizeof(Middleware));
  if (m == NULL) return NULL;

  http_func* f = calloc(DEF_MIDDLEWARE_SIZE, sizeof(http_func));
  if (f == NULL) {
    free(m);
    return NULL;
  }

  m->middlewares = f;
  m->_cap = DEF_MIDDLEWARE_SIZE;
  m->_len = 0;
  m->inherit = TRUE;
  return m;
}

void free_middleware(Middleware* m) {
  if (m == NULL) return;

  free(m->middlewares);
  free(m);
}
