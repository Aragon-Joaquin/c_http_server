
#include "middleware.h"

#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#include "routes.h"
#include "types.h"
#include "utils.h"

#define DEF_MIDDLEWARE_SIZE 3

Middleware* new_middleware(void) {
  Middleware* m = malloc(sizeof(Middleware));
  if (m == NULL) return NULL;

  middleware_func* f = calloc(DEF_MIDDLEWARE_SIZE, sizeof(middleware_func));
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

int append_middleware(Middleware* m, middleware_func f) {
  if (m == NULL || f == NULL) return -1;

  if (m->_len >= m->_cap) {
    m->_cap *= 2;

    middleware_func* n =
        realloc(m->middlewares, m->_cap * sizeof(middleware_func));
    if (n == NULL) return -1;

    m->middlewares = n;
  }

  m->middlewares[m->_len] = f;
  m->_len += 1;
  return 0;
}
