#ifndef _UTILS_H
#define _UTILS_H

#include <stdio.h>

static inline void print_error(const char* error_msg) {
  char buf[256];
  snprintf(buf, sizeof(buf), "ERROR: %s\n", error_msg);
  perror(buf);
}

#endif
