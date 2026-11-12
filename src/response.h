#ifndef _RESPONSE_H
#define _RESPONSE_H

#include <stdint.h>

#include "body.h"
#include "headers.h"
#include "http.h"

typedef struct {
  char* version;
  status_codes code;
  http_headers* headers;
  http_body* body;

  int64_t _cap;
  int64_t _length;
  char* _buf;
} http_response;

// const char* response =
//     "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: "
//     "13\r\n\r\nHello, World!";

#endif  // !_RESPONSE_H
