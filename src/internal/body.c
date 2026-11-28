

#include "body.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define BODY_DEF_CAPACITY 1024      // 1kb
#define MAX_BODY_CAPACITY 10485760  // 10mb

http_body* body_new(void) {
  http_body* b = malloc(sizeof(http_body));
  if (b == NULL) return NULL;

  b->body = calloc(BODY_DEF_CAPACITY, sizeof(char));
  if (b->body == NULL) {
    free(b);
    return NULL;
  }
  b->capacity = BODY_DEF_CAPACITY;
  b->length = 0;

  return b;
}

int body_concat(http_body* b, const char* item, size_t s) {
  if (b == NULL || s > MAX_BODY_CAPACITY) return -1;

  if (s == 0) return -1;

  if ((b->length + s) > b->capacity) {
    size_t req = (b->length + s);
    if (req > MAX_BODY_CAPACITY) return -1;

    size_t new_c = b->capacity == 0 ? 128 : b->capacity;
    while (new_c < req) {
      new_c *= 5;
      if (new_c < MAX_BODY_CAPACITY) continue;
      new_c = MAX_BODY_CAPACITY;
      break;
    }

    if (req > new_c) return -1;
    char* nb = realloc(b->body, new_c);
    if (nb == NULL) return -1;

    b->capacity = new_c;
    b->body = nb;
  }

  memcpy(b->body + b->length, item, s);
  b->length += s;
  return 0;
}

void free_body(http_body* b) {
  if (b == NULL) return;
  free(b->body);
  free(b);
}
