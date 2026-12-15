#include "routes.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "http.h"
#include "middleware.h"
#include "request.h"
#include "response.h"
#include "types.h"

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
  free_middleware(n->mid);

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

  Middleware* m = new_middleware();
  if (m == NULL) {
    free(r);
    return NULL;
  }

  CreoFunc* fun = calloc(HTTP_METHOD_COUNT, sizeof(CreoFunc));
  if (fun == NULL) {
    free(r);
    free_middleware(m);
    return NULL;
  }

  r->route = strdup(route);
  r->parent = parent;
  r->funcs = fun;
  r->mid = m;

  struct route_children* c = init_children();
  if (c == NULL) {
    free_node(r);
    return NULL;
  }

  r->_children = c;

  return r;
}

typedef route_node*(walk_func)(route_node * parent, const char* segment);

static route_node* walk_path(route_node* r, const char* pattern,
                             walk_func on_search, walk_func on_miss) {
#define MAX_SLASH_LEN 255
  if (r == NULL || pattern == NULL) return NULL;

  while (*pattern == '/') pattern++;  // skip first '/'
  if (*pattern == '\0') return r;     // if its only '/'

  // we get the "health" out of "health/status"
  char* next_slash = strchr(pattern, '/');  // /status
  size_t slash_len =
      next_slash ? (size_t)(next_slash - pattern) : strlen(pattern);

  if (slash_len >= MAX_SLASH_LEN) return NULL;

  char prev_slash[slash_len + 1];
  memcpy(prev_slash, pattern, slash_len);  // health
  prev_slash[slash_len] = '\0';

  // if it returned NULL...
  next_slash = next_slash != NULL ? next_slash : "/";

  // we search if it already exists
  if (r->_children != NULL && r->_children->items != NULL) {
    for (int i = 0; i < r->_children->_len; i++) {
      route_node* n = r->_children->items[i];
      if (n == NULL || n->route == NULL) continue;

      if (strncmp(n->route, prev_slash, slash_len) == 0 &&
          n->route[slash_len] == '\0') {
        route_node* target = n;
        if (on_search != NULL) {
          target = on_search(n, prev_slash);
          if (target == NULL) return NULL;
        }
        return walk_path(target, next_slash, on_search, on_miss);
      }
    }
  }

  if (on_miss == NULL) return NULL;

  route_node* new_r = on_miss(r, prev_slash);
  if (new_r == NULL) return NULL;

  return walk_path(new_r, next_slash, on_search, on_miss);
}

inline static route_node* node_create(route_node* r, const char* prefix) {
  route_node* node = create_node(prefix, r);
  if (node == NULL) return NULL;
  if (add_children(r->_children, node) < 0) return NULL;

  return node;
}

route_node* search_node(route_node* r, const char* path) {
  return walk_path(r, path, NULL, NULL);
}

static route_node* create_child_on_miss(route_node* r, const char* segment) {
  return node_create(r, segment);
}

route_node* match_node(route_node* r, const char* pattern) {
  return walk_path(r, pattern, NULL, create_child_on_miss);
}

// NOTE: middlewares
static void next(CreoContext* ctx) {
  if (ctx == NULL) {
    ctx->success = -1;
    return;
  }

  ctx->current_index++;
  if (ctx->current_index >= ctx->total_count) return;

  MiddlewareFunc c = ctx->chain[ctx->current_index];
  if (c == NULL) return;
  c(ctx->req, ctx->res, next, ctx);
}

int execute_middlewares(route_node* n, Request* req, ResponseWriter* res) {
  if (n == NULL || req == NULL || res == NULL) return -1;

  Middleware* chain = new_middleware();
  if (chain == NULL) return -1;

  for (route_node* cnode = n; cnode != NULL; cnode = cnode->parent) {
    if (!cnode->mid || cnode->mid->_len <= 0) continue;

    Middleware* m = cnode->mid;
    for (int i = m->_len - 1; i >= 0; i--) {
      MiddlewareFunc mw = m->middlewares[i];
      if (!mw) continue;
      if (append_middleware(chain, mw) < 0) {
        free_middleware(chain);
        return -1;
      }
    }
  }

  CreoContext ctx = {.chain = chain->middlewares,
                     .current_index = -1,
                     .total_count = chain->_len,
                     .req = req,
                     .res = res,
                     .success = 0};

  next(&ctx);

  if (ctx.current_index < chain->_len || ctx.success != 0) {
    free_middleware(chain);
    return -1;
  }

  free_middleware(chain);
  return 0;
}
