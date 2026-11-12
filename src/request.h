#ifndef _REQUEST_H
#define _REQUEST_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#include "body.h"
#include "headers.h"
#include "http.h"

typedef enum { REQUEST_LINE, HEADERS, BODY, FINISH } state_machine;

typedef struct {
  http_methods method;
  char* path;
  char* protocol;
  char* version;
} http_request_line;

typedef struct {
  http_request_line* request_line;
  http_headers* headers;
  http_body* body;

  // WARN: private
  state_machine _state;

} http_request;

http_request* read_request(int c_sckt);
void free_request(http_request* r);

#endif  // !_REQUEST_HTTP_H
