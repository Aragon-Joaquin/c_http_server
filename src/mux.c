#include <stdio.h>
#include <unistd.h>

#include "api.h"
#include "internal/middleware.h"
#include "internal/request.h"
#include "internal/routes.h"
#include "server.h"

inline static void error_route(char* pattern, const char* route) {
  fprintf(stderr, "[ERROR]: Cannot assign pattern %s to route %s \n", pattern,
          route);
}

void get(creo_server* r, char* pattern, http_func f) {
  route_node* n = match_node(r->root, pattern);
  if (n == NULL) {
    error_route(pattern, r->root->route);
    return;
  }
  n->funcs[GET] = f;
}

void put(creo_server* r, char* pattern, http_func f) {
  route_node* n = match_node(r->root, pattern);
  if (n == NULL) {
    error_route(pattern, r->root->route);
    return;
  }
  n->funcs[PUT] = f;
}

void post(creo_server* r, char* pattern, http_func f) {
  route_node* n = match_node(r->root, pattern);
  if (n == NULL) {
    error_route(pattern, r->root->route);
    return;
  }
  n->funcs[POST] = f;
}

void patch(creo_server* r, char* pattern, http_func f) {
  route_node* n = match_node(r->root, pattern);
  if (n == NULL) {
    error_route(pattern, r->root->route);
    return;
  }
  n->funcs[PATCH] = f;
}

void delete(creo_server* r, char* pattern, http_func f) {
  route_node* n = match_node(r->root, pattern);
  if (n == NULL) {
    error_route(pattern, r->root->route);
    return;
  }
  n->funcs[DELETE] = f;
}

void middleware(creo_server* r, char* pattern, http_func f) {
  route_node* n = match_node(r->root, pattern);
  if (n == NULL) {
    fprintf(stderr, "[ERROR]: Cannot assign pattern %s to middleware! \n",
            pattern);
    return;
  }

  if (append_middleware(n->mid, f) < 0)
    fprintf(stderr, "[ERROR]: Couldn't append middleware to %s\n", pattern);
}
