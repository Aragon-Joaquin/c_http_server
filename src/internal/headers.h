#ifndef _HEADERS_H
#define _HEADERS_H

#include <stddef.h>
#include <stdint.h>
#define MAX_HEADER_KEY_LEN 50
#define MAX_HEADER_VAL_LEN 200
#define MAX_HEADER_LENGTH ((MAX_HEADER_KEY_LEN) + (MAX_HEADER_VAL_LEN))

#define MAXIMUM_HEADERS 100

typedef struct {
  const char* key;
  const char* value;
} header;

typedef struct {
  header** list;
  int length;
  int capacity;

  // just to avoid searching for it later on. maybe put this into another struct
} http_headers;

http_headers* headers_new(int cap);
int header_add_header(http_headers* h, header* new_h);
int header_add(http_headers* h, const char* key, const char* val);

header* parse_header(const char* header_buf);

void free_headers(http_headers* h);

#endif  // !_HEADERS_H
