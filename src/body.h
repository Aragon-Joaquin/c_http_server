
#ifndef _BODY_H
#define _BODY_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

typedef struct {
  char* body;
  size_t length;
  int64_t capacity;

} http_body;

http_body* body_new(void);
int body_concat(http_body* b, const char* item, size_t s);
void free_body(http_body* b);

#endif
