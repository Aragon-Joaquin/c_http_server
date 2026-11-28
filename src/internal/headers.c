#include "headers.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#include "utils.h"

// Each header field consists of a name followed immediately by a colon (":"),
// a single space (SP) character, and the field value.

#define HEADER_SEPARATOR ": "

static void free_header(header* h) {
  if (h == NULL) return;
  free((void*)h->key);
  free((void*)h->value);
  free(h);
}

header* parse_header(char* header_buf) {
  if (header_buf == NULL) return NULL;
  char* cursor = header_buf;
  char* key = string_split(&cursor, HEADER_SEPARATOR, MAX_HEADER_KEY_LEN);
  if (key == NULL) return NULL;

  char* value = string_copy_end(cursor, MAX_HEADER_VAL_LEN);
  if (value == NULL) {
    free(key);
    return NULL;
  }

  header* h = malloc(sizeof(header));
  h->key = key;
  h->value = value;

  return h;
}

void free_headers(http_headers* headers) {
  if (headers == NULL) return;
  for (int i = 0; i < headers->length; i++) free_header(headers->list[i]);
  free(headers->list);
  free(headers);
}

http_headers* headers_new(int cap) {
  http_headers* h = malloc(sizeof(http_headers));
  if (h == NULL) return NULL;

  h->length = 0;
  h->capacity = cap < 0 ? 10 : cap;
  h->list = calloc(h->capacity, sizeof(header*));

  if (h->list == NULL) {
    free(h);
    return NULL;
  }

  return h;
}

int header_add_header(http_headers* h, header* new_h) {
  if (h == NULL) return -1;

  int next_len = h->length + 1;
  if (next_len > MAXIMUM_HEADERS) return -1;

  if (next_len > h->capacity) {
    int c = h->capacity * 2;
    h->capacity = c > MAXIMUM_HEADERS ? MAXIMUM_HEADERS : c;

    header** l = realloc(h->list, sizeof(header*) * h->capacity);
    if (l == NULL) return -1;

    h->list = l;
  }

  h->list[h->length] = new_h;
  h->length += 1;
  return 0;
}

int header_add(http_headers* h, const char* key, const char* val) {
  header* head = malloc(sizeof(header));
  if (head == NULL) return -1;

  char* k = strdup(key);
  if (k == NULL) {
    free(head);
    return -1;
  }

  char* v = strdup(val);
  if (v == NULL) {
    free(k);
    free(head);
    return -1;
  }

  head->key = k;
  head->value = v;

  if (header_add_header(h, head) < 0) {
    free(v);
    free(k);
    free(head);
    return -1;
  }
  return 0;
}
