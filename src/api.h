#ifndef _API_H
#define _API_H

#include "internal/middleware.h"
#include "internal/request.h"
#include "internal/response.h"
#include "internal/types.h"

// NOTE: for the lsp to autocomplete in api.h instead of internal
typedef http_request Request;
typedef http_response ResponseWriter;

typedef http_func CreoFunc;
typedef next_func Next;
typedef middleware_ctx CreoContext;

typedef enum {
  TEXT_PLAIN = 0,
  TEXT_HTML,
  APPLICATION_JSON,
  IMAGE_PNG,
  OCTET_STREAM,
} content_mimetype;

#define MIMETYPES_COUNT 5

extern const char* const all_mimetypes[MIMETYPES_COUNT];

int write_body(http_response* r, const char* message, content_mimetype ctype);

#endif  // !_API_H
