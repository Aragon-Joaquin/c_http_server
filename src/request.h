#ifndef _REQUEST_H
#define _REQUEST_H

#include "headers.h"
#include "http.h"

typedef struct {
  http_methods method;
  char* path;
  char* version;
} http_request_line;

typedef struct {
  http_request_line request_line;
  http_headers headers;
  int body_length;
  char* body;
} http_request;

#endif  // !_REQUEST_H
