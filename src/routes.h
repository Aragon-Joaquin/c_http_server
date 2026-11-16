#ifndef _ROUTES_H
#define _ROUTES_H

#include "internal/request.h"
#include "internal/response.h"

typedef void (*http_func)(http_request* req, http_response* res);

// we treat :id as different routes.
// /foo/bar/:id != /foo/bar
struct route_children;

struct Node {
  // middlewares[]
  // bool inherint_parent_middlewares
  struct Node* parent;
  const char* route;
  http_func* funcs;  // Node[GET] -> get(), non routes = Node[PUT] -> NULL
  struct route_children* _children;
} typedef route_node;

struct route_children {
  int _cap;
  int _len;
  route_node** items;
};

route_node* create_node(const char* route, route_node* parent);
void free_node(route_node* n);

#endif
