#ifndef _POOL_H
#define _POOL_H

#include <stddef.h>

#include "utils.h"

#define MAX_CONCURRENT_CONNECTIONS 1000
#define KEEP_ALIVE_STR "keep-alive"
#define KEEP_ALIVE_LEN 10

typedef struct {
  // struct sockaddr_storage addr;
  // socklen_t addr_len;
  int fd;
  Bool keep_alive;
} Connection;

typedef struct {
  size_t len;
  Connection* items[MAX_CONCURRENT_CONNECTIONS];
} conn_pool;

conn_pool* new_conn_pool(void);
Connection* client_add(conn_pool* m, int fd);
Connection* client_find(conn_pool* m, int fd, size_t* index_ref);
void client_remove(conn_pool* m, int fd);
void free_connections(conn_pool* m);

#endif /* ifndef _POOL_H */
