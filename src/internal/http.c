#include "http.h"

#include <string.h>
#include <unistd.h>

const char* all_http_methods[HTTP_METHOD_COUNT] = {"GET", "PUT", "POST",
                                                   "PATCH", "DELETE"};

inline const char* get_http_method(http_methods s) {
  return s < 0 || s >= HTTP_METHOD_COUNT ? "UNKNOWN" : all_http_methods[s];
}

http_methods get_method_by_string(char* method) {
  if (method == NULL) return -1;

  if (strcmp(method, all_http_methods[GET]) == 0) return GET;
  if (strcmp(method, all_http_methods[PUT]) == 0) return PUT;
  if (strcmp(method, all_http_methods[POST]) == 0) return POST;
  if (strcmp(method, all_http_methods[PATCH]) == 0) return PATCH;
  if (strcmp(method, all_http_methods[DELETE]) == 0) return DELETE;
  return -1;
}

char* get_status_code_desc(status_codes s) {
  switch (s) {
    case OK:
      return "OK";
    case NOT_FOUND:
      return "Not Found";
    case INTERNAL_SERVER_ERROR:
      return "Internal Server Error";
    default:
      return "Unknown";
  }
}
