#include <stdio.h>
#include <string.h>

#include "server.h"

static void error_route(char* pattern, char* route) {
  char buf[40 + strlen(pattern) + strlen(route)];
  snprintf(buf, sizeof(buf), "Cannot assign pattern %s to route %s", pattern,
           route);
  perror(buf);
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
