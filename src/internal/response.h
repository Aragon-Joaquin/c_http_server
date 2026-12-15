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
} ResponseWriter;

ResponseWriter* response_new(void);
void response_send(ResponseWriter* r, int fd);
void free_response(ResponseWriter* r);

#endif  // !_RESPONSE_H
