#ifndef _API_H
#define _API_H

#include "internal/request.h"
#include "internal/response.h"

typedef void (*http_func)(http_request* req, http_response* res);

typedef enum {
  TEXT_PLAIN = 0,
  TEXT_HTML,
  APPLICATION_JSON,
  IMAGE_PNG,
  OCTET_STREAM,
} content_type;

#define MIMETYPES_COUNT 5

extern const char* const all_mimetypes[MIMETYPES_COUNT];

int write_body(http_response* r, const char* message, content_type ctype);

#endif  // !_API_H
