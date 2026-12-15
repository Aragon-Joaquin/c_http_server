
#include "middleware.h"

#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "utils.h"

#define DEF_MIDDLEWARE_SIZE 3

Middleware* new_middleware(void) {
  Middleware* m = malloc(sizeof(Middleware));
  if (m == NULL) return NULL;

  MiddlewareFunc* f = calloc(DEF_MIDDLEWARE_SIZE, sizeof(MiddlewareFunc));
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

int append_middleware(Middleware* m, MiddlewareFunc f) {
  if (m == NULL || f == NULL) return -1;

  if (m->_len >= m->_cap) {
    m->_cap *= 2;

    MiddlewareFunc* n =
        realloc(m->middlewares, m->_cap * sizeof(MiddlewareFunc));
    if (n == NULL) return -1;

    m->middlewares = n;
  }

  m->middlewares[m->_len] = f;
  m->_len += 1;
  return 0;
}

int context_add(CreoContext* c, void* d) {
  if (c == NULL || d == NULL) return -1;

  if (c->_data_len >= MAX_DATA_CONTEXT) return -1;

  for (int i = 0; i < MAX_DATA_CONTEXT; i++) {
    void* da = c->_data[i];
    if (da != NULL) continue;
    c->_data[i] = d;
    c->_data_len++;
    return i;
  }
  return -1;
}

void context_delete(CreoContext* c, int id) {
  if (c == NULL || id < 0) return;

  c->_data[id] = NULL;
  c->_data_len--;
}

inline void* context_get(CreoContext* c, int id) {
  if (id >= MAX_DATA_CONTEXT || id < 0) return NULL;
  return c->_data[id];
}
