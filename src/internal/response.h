#ifndef _RESPONSE_H
#define _RESPONSE_H

#include <stddef.h>
#include <stdint.h>

#include "body.h"
#include "headers.h"
#include "http.h"

typedef struct {
  char* version;
  status_codes code;
  http_headers* headers;
  http_body* body;

  size_t _cap;
  size_t _length;
  char* _buf;
} http_response;

http_response* response_new(void);
void response_send(http_response* r, int fd);
void free_response(http_response* r);

#endif  // !_RESPONSE_H
