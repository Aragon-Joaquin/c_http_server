#include "request.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdnoreturn.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#include "http.h"
#include "utils.h"

#define BUFFER_SIZE 4096
// #define NEEDS_MORE_DATA (-1)
#define ERROR_ABORT (-2)

static http_methods get_method(char* method) {
  if (method == NULL) return -1;

  if (strcmp(method, all_http_methods[GET]) == 0) return GET;
  if (strcmp(method, all_http_methods[PUT]) == 0) return PUT;
  if (strcmp(method, all_http_methods[POST]) == 0) return POST;
  if (strcmp(method, all_http_methods[PATCH]) == 0) return PATCH;
  if (strcmp(method, all_http_methods[DELETE]) == 0) return DELETE;
  return -1;
}

// TODO: make cleanup of this
static http_request_line* parse_request_line(char* buf) {
#define MAX_METHOD_LEN 10
#define MAX_VERSION_LEN 4
#define MAX_PATH_LEN 100

  http_request_line* r_line = malloc(sizeof(http_request_line));
  if (r_line == NULL) return NULL;

  // NOTE: get method
  char* substr_method = strstr(buf, " ");
  if (substr_method == NULL) return NULL;

  size_t method_len = substr_method - buf;
  char method[MAX_METHOD_LEN];
  memcpy(method, buf, method_len + 1);
  method[method_len] = '\0';

  http_methods m = get_method(method);
  if (m < 0) return NULL;
  r_line->method = m;

  // NOTE: get path
  char* path_start = substr_method + 1;  // skip the first " "
  char* substr_path = strstr(path_start, " ");
  if (substr_path == NULL) return NULL;

  size_t path_len = substr_path - path_start;
  if (path_len > MAX_PATH_LEN) return NULL;

  char* path = malloc(path_len + 1);  // +1 null terminated
  if (path == NULL) return NULL;

  memcpy(path, path_start, path_len);
  path[path_len] = '\0';

  r_line->path = path;

  // NOTE: get http ver (HTTP/1.1)
  char* protocol_start = substr_path + 1;              // skip second " "
  char* substr_version = strstr(protocol_start, "/");  // skip the http part
  if (substr_version == NULL) return NULL;

  size_t protocol_len = substr_version - protocol_start;
  if (protocol_len != strlen("HTTP")) return NULL;

  char* protocol = malloc(protocol_len + 1);
  if (protocol == NULL) return NULL;

  memcpy(protocol, protocol_start, protocol_len);
  protocol[protocol_len] = '\0';

  if (strcmp(protocol, "HTTP") != 0) return NULL;

  char* version_start = substr_version + 1;

  size_t version_len = strcspn(version_start, HTTP_LINE_FEED);
  if (version_len <= 0 || version_len > MAX_VERSION_LEN) return NULL;

  char* version = malloc(MAX_VERSION_LEN + 1);
  memcpy(version, version_start, version_len);
  version[MAX_VERSION_LEN] = '\0';

  r_line->protocol = protocol;
  r_line->version = version;
  return r_line;
}

static ssize_t steps(http_request* r, char* buf, size_t buf_len) {
  switch (r->_state) {
    case REQUEST_LINE: {
      char* substr = strstr(buf, HTTP_LINE_FEED);

      // path = 100b + method = 7b + ver = 11b. cannot surpass the 4096 in ANY
      // case, some1 is trying something nasty
      if (substr == NULL) return ERROR_ABORT;

      ssize_t index = substr - buf;
      char* req_line = malloc(index + 1);  // null terminator

      if (req_line == NULL) {
        print_error("Cannot locate n bytes to request_l[index]");
        return ERROR_ABORT;
      }

      memcpy(req_line, buf, index);
      req_line[index] = '\0';

      // get method
      http_request_line* rline = parse_request_line(req_line);
      free(req_line);
      if (rline == NULL) return ERROR_ABORT;

      r->request_line = rline;
      r->_state = HEADERS;
    }

    case HEADERS:
      r->_state = BODY;

    case BODY:
      r->_state = FINISH;

    case FINISH:
      return (ssize_t)buf_len;
  }
  return 0;
}

// NOTE: public
http_request* read_request(int c_sckt) {
  // struct timeval timeout;
  // timeout.tv_sec = 0;
  // timeout.tv_usec = 100;

  http_request* r = malloc(sizeof(http_request));
  r->_state = REQUEST_LINE;

  char buf[BUFFER_SIZE];
  ssize_t t = 0;

  while (1) {
    size_t remaining_space = BUFFER_SIZE - t - 1;

    if (remaining_space == 0) {
      print_error(
          "Buffer full, steps() isnt consuming data or line exceeds "
          "BUFFER_SIZE");
      return NULL;
    }

    // -1 for \0
    ssize_t b_read = read(c_sckt, buf + t, remaining_space);

    if (b_read <= 0) {
      if (b_read < 0) {
        print_error("error while reading through the buffer");
        return NULL;
      }
      // eof
      return r;
    }

    t += b_read;
    buf[t] = '\0';

    // returns up to the useful bytes it read.
    // > if it returned the same as t, it means it consumed all the bytes
    // > if it returned >0 && <t, it consumed what it could but it left some
    // data unused
    // > if it returned <0, an error happened
    // > if it returned exactly 0 (not possible), then the buffer is stuck
    ssize_t b = steps(r, buf, t);
    if (b_read < (BUFFER_SIZE - 1) && b == t) return r;

    if (b < 0) {
      fprintf(stderr,
              "steps returned less bytes than expected. something happened. "
              "code: %ld\n",
              b);
      return NULL;
    }

    if (b < t) {
      memmove(buf, buf + b, t - b);
      t = t - b;
    } else {
      t = 0;
    }
    buf[t] = '\0';
  };

  return r;
}

void free_request(http_request* r) {
  if (r->request_line != NULL) {
    free(r->request_line->protocol);
    free(r->request_line->path);
    free(r->request_line->version);
    free(r->request_line);
  }
}
