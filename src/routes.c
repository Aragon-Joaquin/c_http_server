#include "routes.h"

#include <stdlib.h>
#include <unistd.h>

#include "internal/http.h"

#define DEF_CHILDREN_SIZE 5

void free_node(route_node* n) {
  if (n == NULL) return;

  for (int i = 0; i < n->_children->_len; i++) free(n->_children->items[i]);

  free(n->_children->items);
  free(n->_children);
  free(n->funcs);
  free(n);
}

static int add_children(struct route_children* r, route_node* node) {
  if (r == NULL) return -1;

  if ((r->_len + 1) > r->_cap) {
    r->_cap *= 2;
    route_node** n = realloc(r->items, r->_cap);
    if (n == NULL) return -1;

    r->items = n;
  }

  r->items[r->_len] = node;
  r->_len += 1;

  return 0;
}

static struct route_children* init_children(void) {
  struct route_children* c = malloc(sizeof(struct route_children));
  if (c == NULL) return NULL;

  route_node** i = calloc(DEF_CHILDREN_SIZE, sizeof(route_node*));
  if (i == NULL) {
    free(c);
    return NULL;
  }

  c->_cap = DEF_CHILDREN_SIZE;
  c->_len = 0;
  c->items = i;
  return c;
}

// static void add_route() {}
// static int append_node(route_node* parent) {}

route_node* create_node(const char* route, route_node* parent) {
  route_node* r = malloc(sizeof(route_node));
  if (r == NULL) return NULL;

  http_func* fun = calloc(HTTP_METHOD_COUNT, sizeof(http_func));
  if (fun == NULL) {
    free(r);
    return NULL;
  }

  r->route = route;
  r->parent = parent;
  r->funcs = fun;

  struct route_children* c = init_children();
  if (c == NULL) {
    free_node(r);
    return NULL;
  }

  r->_children = c;

  return r;
}
