#ifndef _ROUTES_H
#define _ROUTES_H

#include "middleware.h"
#include "request.h"
#include "response.h"
#include "types.h"

// we treat :id as different routes.
// /foo/bar/:id != /foo/bar
struct route_children;

typedef struct Node {
  struct Node* parent;
  const char* route;
  Middleware* mid;
  CreoFunc* funcs;  // Node[GET] -> get(), non routes = Node[PUT] -> NULL
  struct route_children* _children;
} route_node;

struct route_children {
  int _cap;
  int _len;
  route_node** items;
};

route_node* create_node(const char* route, route_node* parent);
void free_node(route_node* n);
int add_children(struct route_children* r, route_node* node);
route_node* match_node(route_node* r, const char* pattern);
route_node* search_node(route_node* r, const char* path);
int execute_middlewares(route_node* n, Request* req, ResponseWriter* res);

#endif
