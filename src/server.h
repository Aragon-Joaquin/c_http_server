#ifndef _SERVER_H
#define _SERVER_H

#include "internal/pool.h"
#include "internal/routes.h"

typedef enum {
  UNSET,
  OPT_FALSE,
  OPT_TRUE,
} BoolOpt;

typedef struct {
  BoolOpt listen_signals;
} creo_opts;

typedef struct {
  int _fd;
  const char* _port;
  route_node* root;
  conn_pool* connections;
  creo_opts* opts;
} creo_server;

creo_server* new_server(const char* port, creo_opts* opts);
int listen_server(creo_server* s);
void free_server(creo_server* s);

#endif
