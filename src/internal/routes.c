#include "routes.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "http.h"

#define DEF_CHILDREN_SIZE 5

static struct route_children* init_children(void) {
  struct route_children* c = malloc(sizeof(struct route_children));
  if (c == NULL) return NULL;

  route_node** i = calloc(DEF_CHILDREN_SIZE, sizeof(route_node*));
  if (i == NULL) {
    free(c);
    return NULL;
  };

  c->_cap = DEF_CHILDREN_SIZE;
  c->_len = 0;
  c->items = i;
  return c;
}

void free_node(route_node* n) {
  if (n == NULL) return;

  free((void*)n->route);
  // for (int i = 0; i < HTTP_METHOD_COUNT; i++) {
  //   http_func f = n->funcs[i];
  //   if (f == NULL) continue;
  //   free(f);
  // }
  free(n->funcs);

  for (int i = 0; i < n->_children->_len; i++) {
    route_node* nd = n->_children->items[i];
    free_node(nd);
  }

  free(n->_children->items);
  free(n->_children);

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

  r->route = strdup(route);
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

route_node* search_node(route_node* r, const char* path) {
  if (r == NULL || path == NULL) return NULL;

  while (*path == '/') path++;
  if (*path == '\0') return r;

  if (r->_children == NULL || r->_children->items == NULL) return NULL;

  char* slash = strchr(path, '/');
  size_t seg_len = slash ? (size_t)(slash - path) : strlen(path);

  char total_path[seg_len + 1];
  memcpy(total_path, path, seg_len);
  total_path[seg_len] = '\0';

  for (int i = 0; i < r->_children->_len; i++) {
    route_node* n = r->_children->items[i];
    if (n == NULL || n->route == NULL) continue;

    if (strncmp(n->route, total_path, seg_len) == 0 &&
        n->route[seg_len] == '\0')
      return search_node(n, slash != NULL ? slash : "");
  }
  return NULL;
}

inline static route_node* node_create(route_node* r, const char* prefix) {
  route_node* node = create_node(prefix, r);
  if (node == NULL) return NULL;
  if (add_children(r->_children, node) < 0) return NULL;

  return node;
}

route_node* match_node(route_node* r, const char* pattern) {
#define MAX_ROUTE_LEN 100
  if (r == NULL || pattern == NULL) return NULL;

  while (*pattern == '/') pattern++;  // skip first '/'
  if (*pattern == '\0') return r;     // if its only '/'

  // we get the "health" out of "health/status"
  char* next_slash = strchr(pattern, '/');  // /status
  size_t slash_len =
      next_slash ? (size_t)(next_slash - pattern) : strlen(pattern);

  char prev_slash[slash_len + 1];
  memcpy(prev_slash, pattern, slash_len);  // health
  prev_slash[slash_len] = '\0';

  // if it returned NULL...
  next_slash = next_slash != NULL ? next_slash : "/";

  // not necessary but whatever
  // if (r->_children == NULL || r->_children->items == NULL) goto create;

  // we search if it already exists
  for (int i = 0; i < r->_children->_len; i++) {
    route_node* n = r->_children->items[i];
    if (n == NULL || n->route == NULL) continue;

    if (strncmp(n->route, prev_slash, slash_len) == 0 &&
        n->route[slash_len] == '\0')
      return match_node(n, next_slash);
  }

  // if not, append the children to the current parent node
  route_node* node = node_create(r, prev_slash);
  return match_node(node, next_slash);
}
