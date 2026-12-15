#include "api.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "internal/headers.h"
#include "internal/middleware.h"
#include "internal/request.h"
#include "internal/response.h"

const char* const all_mimetypes[MIMETYPES_COUNT] = {
    "text/plain",
    "text/html",
    "application/json",
    "image/png",
    "application/octet-stream",
};

static inline const char* get_mimetype(ContentMimetype ctype) {
  return ctype < 0 || ctype >= MIMETYPES_COUNT ? all_mimetypes[0]
                                               : all_mimetypes[ctype];
}

int write_body(ResponseWriter* r, const char* message, ContentMimetype ctype) {
  char msg_len[16];  // 16 characters for the len
  size_t len = strlen(message);

  int written = snprintf(msg_len, sizeof(msg_len), "%zu", len);
  if (written < 0 || (size_t)written >= sizeof(msg_len)) {
    message = "0";
    written = 1;
  }

  msg_len[written] = '\0';

  if (body_concat(r->body, message, len) < 0) return -1;

  header_add(r->headers, "Content-Length", msg_len);
  header_add(r->headers, "Content-Type", get_mimetype(ctype));

  return 0;
}

static void rate_limiter(Request* req, ResponseWriter* res, Next n,
                         CreoContext* ctx) {
  (void)req;
  (void)res;
  n(ctx);
}

MiddlewareFunc rate_limiter_middleware(int seconds) {
  (void)seconds;
  return rate_limiter;
}

void logging_middleware(Request* req, ResponseWriter* res, Next n,
                        CreoContext* ctx) {
  (void)res;
  time_t tm = time(NULL);
  char* now;

  now = strtok(ctime(&tm), "\n");

  printf("[%s@%s] %s %s\n", req->client.ip, now, req->request_line->method,
         req->request_line->path);
  n(ctx);
}

// void cors_middleware(Request* req, ResponseWriter* res, Next n,
//                      CreoContext* ctx) {
//   sprintf(res->headers[res->header_count++], "Access-Control-Allow-Origin:
//   *"); sprintf(res->headers[res->header_count++],
//           "Access-Control-Allow-Methods: GET, POST, PUT, DELETE");
//   sprintf(res->headers[res->header_count++],
//           "Access-Control-Allow-Headers: Content-Type, Authorization");
//   n(ctx);
// }
