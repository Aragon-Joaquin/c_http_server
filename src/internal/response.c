#include "response.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "body.h"
#include "headers.h"
#include "http.h"

#define DEFAULT_BUF_CAPACITY 1000

static void add_buff(ResponseWriter* r, char* append, size_t size) {
  if (r == NULL || append == NULL) return;

  if ((size + r->_length) > r->_cap) {
    size_t new_c = (r->_cap + size) * 2;
    char* nb = realloc(r->_buf, new_c);
    if (nb == NULL) return;
    r->_buf = nb;
    r->_cap = new_c;
  }

  memcpy(r->_buf + r->_length, append, size);
  r->_length += size;
}

ResponseWriter* response_new(void) {
  ResponseWriter* res = malloc(sizeof(ResponseWriter));
  if (res == NULL) return NULL;

  res->code = OK;
  res->version = "HTTP/1.1";
  res->headers = headers_new(10);
  res->body = body_new();

  res->_cap = DEFAULT_BUF_CAPACITY;
  res->_length = 0;
  res->_buf = malloc(DEFAULT_BUF_CAPACITY);
  if (res->_buf == NULL) {
    free(res);
    return NULL;
  }

  return res;
}

// const char* response =
//     "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: "
//     "13\r\n\r\nHello, World!";

void response_send(ResponseWriter* r, int fd) {
  // NOTE: Response line
#define RLINE_DEF_SIZE 200
  char r_line[RLINE_DEF_SIZE];
  char* status_desc = get_status_code_desc(r->code);
  if (snprintf(r_line, RLINE_DEF_SIZE, "%s %d %s\r\n", r->version, r->code,
               status_desc) < 0)
    return;

  add_buff(r, r_line, strlen(r_line));

  // NOTE: headers
  for (int i = 0; i < r->headers->unknown->length; i++) {
    header* h = r->headers->unknown->list[i];
    char buf_header[MAX_HEADER_LENGTH];
    if (snprintf(buf_header, RLINE_DEF_SIZE, "%s: %s\r\n", h->key, h->value) <
        0)
      continue;

    add_buff(r, buf_header, strlen(buf_header));
  }

  add_buff(r, HTTP_LINE_FEED, strlen(HTTP_LINE_FEED));

  // NOTE: body
  add_buff(r, r->body->body, r->body->length);

  send(fd, r->_buf, r->_length, 0);
}

void free_response(ResponseWriter* res) {
  if (res == NULL) return;

  free_headers(res->headers);
  free_body(res->body);
  if (res->_buf != NULL) free(res->_buf);
  free(res);
}
