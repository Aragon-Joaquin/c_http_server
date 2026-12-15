#ifndef _API_H
#define _API_H

#include "internal/middleware.h"
#include "internal/request.h"
#include "internal/response.h"
#include "internal/types.h"

// NOTE: for the lsp to autocomplete in api.h instead of internal
typedef ResponseWriter ResponseWriter;
typedef Request Request;

typedef CreoFunc CreoFunc;
typedef MiddlewareFunc MiddlewareFunc;

typedef Next Next;
typedef CreoContext CreoContext;

typedef enum {
  TEXT_PLAIN = 0,
  TEXT_HTML,
  APPLICATION_JSON,
  IMAGE_PNG,
  OCTET_STREAM,
} ContentMimetype;

#define MIMETYPES_COUNT 5

extern const char* const all_mimetypes[MIMETYPES_COUNT];

int write_body(ResponseWriter* r, const char* message, ContentMimetype ctype);
void logging_middleware(Request* req, ResponseWriter* res, Next n,
                        CreoContext* ctx);

#endif  // !_API_H
