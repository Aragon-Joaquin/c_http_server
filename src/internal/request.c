#include "request.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdnoreturn.h>
#include <string.h>
#include <sys/cdefs.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

#include "body.h"
#include "headers.h"
#include "http.h"
#include "utils.h"

#define BUFFER_SIZE 4096
// #define NEEDS_MORE_DATA (-1)
#define ERROR_ABORT (-2)

// TODO: make cleanup of this
static request_line* parse_request_line(char* buf) {
  if (buf == NULL) return NULL;

#define MAX_METHOD_LEN 10
#define MAX_VERSION_LEN 4
#define MAX_PATH_LEN 100

  request_line* r_line = malloc(sizeof(request_line));
  if (r_line == NULL) return NULL;

  char* cursor = buf;

  // NOTE: get method
  char* method_str = string_split(&cursor, " ", MAX_METHOD_LEN);
  http_methods method = get_method_by_string(method_str);
  if (method < 0) {
    free(method_str);
    goto cleanup;
  }

  r_line->_mcode = method;
  r_line->method = strdup(method_str);
  free(method_str);

  // NOTE: get path
  char* path = string_split(&cursor, " ", MAX_PATH_LEN);
  if (path == NULL) goto cleanup;
  r_line->path = path;

  // NOTE: get http ver (HTTP/1.1)
  char* protocol = string_split(&cursor, "/", strlen("HTTP"));
  if (protocol == NULL) goto cleanup;
  r_line->protocol = protocol;

  char* version = string_copy_end(cursor, MAX_VERSION_LEN);
  if (version == NULL) goto cleanup;

  r_line->version = version;

  return r_line;

cleanup:
  if (r_line->path != NULL) free(r_line->path);
  if (r_line->protocol != NULL) free(r_line->protocol);
  if (r_line->version != NULL) free(r_line->version);
  free(r_line);
  return NULL;
}

static ssize_t steps(Request* r, char* buf, size_t buf_len) {
  size_t index = 0;

  // NOTE: not using "break"s is intended :P
  switch (r->_state) {
    case REQUEST_LINE: {
      char* substr = strstr(buf, HTTP_LINE_FEED);

      // path = 100b + method = 7b + ver = 11b. cannot surpass the 4096 in ANY
      // case, some1 is trying something nasty
      if (substr == NULL) return ERROR_ABORT;

      index = substr - buf;
      char* req_line = malloc(index + 1);  // null terminator

      if (req_line == NULL) {
        print_error("Cannot locate n bytes to request_l[index]");
        return ERROR_ABORT;
      }

      memcpy(req_line, buf, index);
      req_line[index] = '\0';

      // get method
      request_line* rline = parse_request_line(req_line);
      free(req_line);
      if (rline == NULL) return ERROR_ABORT;

      index += strlen(HTTP_LINE_FEED);
      buf += index;
      r->request_line = rline;
      r->_state = HEADERS;
      __attribute__((fallthrough));
    }

    case HEADERS: {
      char* header_end = strstr(buf, DOUBLE_HTTP_LINE_FEED);
      char* cursor = buf;

      //  if \r\n\r\n cannot be found, use the remaining buffer space
      char* limit = header_end != NULL ? header_end : (buf + strlen(buf));

      while (cursor < limit) {
        char* header_buf =
            string_split(&cursor, HTTP_LINE_FEED, MAX_HEADER_LENGTH);
        if (header_buf == NULL) return (ssize_t)index;

        header* h = parse_header(header_buf);
        if (h == NULL) {
          free(header_buf);
          return ERROR_ABORT;
        }
        free(header_buf);

        size_t diff = cursor - buf;
        buf += diff;
        index += diff;

        if (header_add_header(r->headers, h) < 0) break;
      }

      int leftover_lf = strlen(HTTP_LINE_FEED);  // skip the leftover \r\n
      index += leftover_lf;
      buf += leftover_lf;

      state_machine m = r->request_line->method != GET ? BODY : FINISH;
      r->_state = m;
      __attribute__((fallthrough));
    }

    case BODY: {
      ssize_t b = 0;  // body len from header

      header* h = get_header(r->headers->known, CONTENT_LENGTH);
      if (h != NULL) {
        char* error;
        b = strtol(h->value, &error, 10);
        if (error == h->value || *error != '\0') {
          printf("body length is invalid: %s - error: %s\n", h->value, error);
          b = 0;
        }
      }

      // cannot get body length
      // TODO: make it consume the entire buffer if not body length was provided
      if (b <= 0) {
        body_concat(r->body, buf, buf_len - index);
        r->_state = FINISH;
        return (ssize_t)buf_len;
      }

      if (body_concat(r->body, buf, b) < 0) return ERROR_ABORT;

      buf += b;
      index += b;
      r->_state = FINISH;
      __attribute__((fallthrough));
    }

    case FINISH:
      return (ssize_t)index;
  }
  return 0;
}

// NOTE: public
Request* read_request(int c_sckt) {
  // struct timeval timeout;
  // timeout.tv_sec = 0;
  // timeout.tv_usec = 100;

  Request* r = malloc(sizeof(Request));
  if (r == NULL) return NULL;

  r->_state = REQUEST_LINE;
  r->headers = headers_new(10);
  r->body = body_new();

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
    ssize_t b_read = recv(c_sckt, buf + t, remaining_space, 0);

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

int request_add_client_fields(Request* r, int fd,
                              struct sockaddr_storage addr) {
  // if its ipv6 just reject.
  if (r == NULL || addr.ss_family != AF_INET) return -1;

  struct sockaddr_in* s = (struct sockaddr_in*)&addr;

  r->client = (Client){
      .fd = fd,  //
      .connect_time = time(NULL),
      .addr = *s,
  };

  if (inet_ntop(AF_INET, &s->sin_addr, r->client.ip, sizeof(r->client.ip)) ==
      NULL) {
    return -1;
  }

  return 0;
}

void free_request(Request* r) {
  if (r->request_line != NULL) {
    free(r->request_line->method);
    free(r->request_line->protocol);
    free(r->request_line->path);
    free(r->request_line->version);
    free(r->request_line);
  }

  free_headers(r->headers);
  free_body(r->body);
  free(r);
}
