#ifndef _UTILS_H
#define _UTILS_H

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static inline void print_error(const char* error_msg) {
  perror(error_msg);
  printf("error: %s\n", strerror(errno));
}

#endif
