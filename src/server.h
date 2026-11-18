#ifndef _SERVER_H
#define _SERVER_H

#include "internal/routes.h"

typedef struct {
} creo_opts;

typedef struct {
  int _fd;
  char* _port;
  route_node* root;
} creo_server;

creo_server* new_server(const char* port, creo_opts* _);
int listen_server(creo_server* s);
void free_server(creo_server* s);

#endif
