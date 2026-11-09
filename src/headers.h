#ifndef _HEADERS_H
#define _HEADERS_H

#define MAXIMUM_HEADERS 100

typedef struct {
  const char* key;
  const char* value;
} header;

typedef struct {
  header headers[MAXIMUM_HEADERS];
  int header_length;
} http_headers;

#endif  // !_HEADERS_H
