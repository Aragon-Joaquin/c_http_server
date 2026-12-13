#include "pool.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "utils.h"

conn_pool* new_conn_pool(void) {
  conn_pool* m = malloc(sizeof(conn_pool));
  if (m == NULL) return NULL;
  m->len = 0;
  return m;
}

Connection* client_add(conn_pool* m, int fd) {
  if (fd < 0 || !m) return NULL;
  if (m->len >= MAX_CONCURRENT_CONNECTIONS) {
    fprintf(stderr, "Reached more than %zu connctions.\n",
            (size_t)MAX_CONCURRENT_CONNECTIONS);

    return NULL;
  }

  Connection* c = malloc(sizeof(Connection));
  if (c == NULL) return NULL;

  c->fd = fd;
  c->keep_alive = FALSE;

  m->items[m->len++] = c;
  return c;
}

Connection* client_find(conn_pool* m, int fd, size_t* index_ref) {
  if (fd < 0 || !m) return NULL;

  for (size_t i = 0; i < m->len; i++) {
    Connection* c = m->items[i];
    if (c == NULL || c->fd != fd) continue;

    if (index_ref != NULL) *index_ref = i;
    return c;
  }

  return NULL;
}

void client_remove(conn_pool* m, int fd) {
  size_t index;
  Connection* c = client_find(m, fd, &index);
  if (!c) return;

  if (c->fd >= 0) close(c->fd);
  free(c);

  m->len--;
  m->items[index] = m->items[m->len];
  m->items[m->len] = NULL;
}

void free_connections(conn_pool* m) {
  if (m == NULL) return;

  for (size_t i = 0; i < m->len; i++) {
    Connection* c = m->items[i];
    if (c == NULL) continue;
    if (c->fd >= 0) close(c->fd);

    free(c);
    m->items[i] = NULL;
  }

  free(m);
}
