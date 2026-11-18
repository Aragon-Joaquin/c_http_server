#include "routes.h"

#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "http.h"
#include "utils.h"

#define DEF_CHILDREN_SIZE 5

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

void free_node(route_node* n) {
  if (n == NULL) return;

  for (int i = 0; i < n->_children->_len; i++) free(n->_children->items[i]);

  free(n->_children->items);
  free(n->_children);
  free(n->funcs);
  free(n);
}

int add_children(struct route_children* r, route_node* node) {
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

route_node* match_node(route_node* r, const char* pattern) {
  if (r == NULL || pattern == NULL) return NULL;
  if (strlen(pattern) < 1 || pattern[0] != '/') return NULL;

  // skip the first '/'
  char* cursor = pattern + 1;

  char* prefix = string_split(&cursor, "/", strlen(pattern));
  if (prefix == NULL) return r;  // /foo

  for (int i = 0; i < r->_children->_len; i++) {
    route_node* n = r->_children->items[i];
    if (n == NULL) continue;

    char* c = n->route;
    char* res = string_split(&c, "/", strlen(prefix));
    if (res == NULL) continue;

    if (strcmp(prefix, res) == 0) return match_node(n, cursor);
  }

  route_node* node = create_node(prefix, r);
  if (node == NULL) return NULL;
  if (add_children(r->_children, node) < 0) return NULL;

  return match_node(node, cursor);
}
