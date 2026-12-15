#ifndef _REQUEST_H
#define _REQUEST_H

#include <arpa/inet.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#include "body.h"
#include "headers.h"
#include "http.h"

typedef enum { REQUEST_LINE, HEADERS, BODY, FINISH } state_machine;

typedef struct {
  char* method;
  char* path;
  char* protocol;
  char* version;
  http_methods _mcode;
} request_line;

typedef struct {
  int fd;
  char ip[INET6_ADDRSTRLEN];
  struct sockaddr_in addr;
  time_t connect_time;
} Client;

typedef struct {
  Client client;
  request_line* request_line;
  http_headers* headers;
  http_body* body;

  // WARN: private
  state_machine _state;

} Request;

Request* read_request(int c_sckt);
void free_request(Request* r);
int request_add_client_fields(Request* r, int fd, struct sockaddr_storage addr);

#endif  // !_REQUEST_HTTP_H
