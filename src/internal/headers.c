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

static const char* const ALL_HEADERS_NAMES[UNKNOWN] = {
    [CONTENT_TYPE] = "Content-Type",
    [CONTENT_LENGTH] = "Content-Length",
    [CONNECTION] = "Connection",
};

static HeaderName give_header_semantic_value(char* k) {
  if (k == NULL || k[0] == '\0') return UNKNOWN;

  switch (k[0]) {
    case 'C':
      if (strcmp(k, ALL_HEADERS_NAMES[CONTENT_TYPE]) == 0) return CONTENT_TYPE;
      if (strcmp(k, ALL_HEADERS_NAMES[CONTENT_LENGTH]) == 0)
        return CONTENT_LENGTH;
      if (strcmp(k, ALL_HEADERS_NAMES[CONNECTION]) == 0) return CONNECTION;
      break;

    default:
      return UNKNOWN;
  }
  return UNKNOWN;
}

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
  h->type = give_header_semantic_value(key);

  return h;
}

void free_headers(http_headers* headers) {
  if (headers == NULL) return;

  // free unknown
  for (int i = 0; i < headers->unknown->length; i++)
    free_header(headers->unknown->list[i]);
  free(headers->unknown->list);
  free(headers->unknown);

  // free known
  for (int i = 0; i < UNKNOWN; i++) free_header(headers->known[i]);
  free(headers);
}

http_headers* headers_new(int cap) {
  http_headers* h = malloc(sizeof(http_headers));
  if (h == NULL) return NULL;

  struct header_vla* unkn = malloc(sizeof(struct header_vla));
  if (unkn == NULL) {
    free(h);
    return NULL;
  }

  unkn->length = 0;
  unkn->capacity = cap < 0 ? 10 : cap;
  unkn->list = calloc(unkn->capacity, sizeof(header*));

  if (unkn->list == NULL) {
    free(h);
    free(unkn);
    return NULL;
  }

  h->unknown = unkn;

  for (int i = 0; i < UNKNOWN; i++) h->known[i] = NULL;

  return h;
}

static int assign_to_known_list(header** known, header* h) {
  if (h->type < 0 && h->type >= UNKNOWN) return -1;
  if (known[h->type] != NULL) return -1;

  known[h->type] = h;
  return 0;
}

int header_add_header(http_headers* _header, header* new_h) {
  if (!_header || !new_h) return -1;

  if (new_h->type != UNKNOWN)
    return assign_to_known_list(_header->known, new_h);

  int next_len = _header->unknown->length + 1;
  if (next_len > MAXIMUM_HEADERS) return -1;

  if (next_len > _header->unknown->capacity) {
    int c = _header->unknown->capacity * 2;
    _header->unknown->capacity = c > MAXIMUM_HEADERS ? MAXIMUM_HEADERS : c;

    header** l = realloc(_header->unknown->list,
                         sizeof(header*) * _header->unknown->capacity);
    if (l == NULL) return -1;

    _header->unknown->list = l;
  }

  _header->unknown->list[_header->unknown->length] = new_h;
  _header->unknown->length += 1;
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
  head->type = give_header_semantic_value(k);

  if (header_add_header(h, head) < 0) {
    free(v);
    free(k);
    free(head);
    return -1;
  }
  return 0;
}

header* get_header(header* head[], HeaderName h) {
  return !head ? NULL : head[(int)h];
}
