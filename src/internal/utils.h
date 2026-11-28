#ifndef _UTILS_H
#define _UTILS_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef enum { FALSE = 0, TRUE = 1 } Bool;

static inline void print_error(const char* error_msg) {
  char buf[256];
  snprintf(buf, sizeof(buf), "ERROR: %s\n", error_msg);
  perror(buf);
}

static inline char* string_split(char** cursor, const char* separator,
                                 size_t max_len) {
  if (cursor == NULL || *cursor == NULL || separator == NULL) return NULL;

  char* start = *cursor;
  char* end = strstr(start, separator);
  if (end == NULL) return NULL;

  size_t length = end - start;
  if (length == 0 || length > max_len) return NULL;

  char* token = malloc(length + 1);
  if (token == NULL) return NULL;  // pedantic

  memcpy(token, start, length);
  token[length] = '\0';

  *cursor = end + strlen(separator);
  return token;
}

static inline char* string_copy_end(char* buf, ssize_t max_len) {
  if (buf == NULL) return NULL;

  size_t cursor_len = strlen(buf);
  if (max_len > 0 && cursor_len > (size_t)max_len) return NULL;

  char* cpend = malloc(cursor_len + 1);
  if (cpend == NULL) return NULL;

  memcpy(cpend, buf, cursor_len);
  cpend[cursor_len] = '\0';
  return cpend;
}

#endif
