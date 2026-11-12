

#include "http.h"

const char* all_http_methods[HTTP_METHOD_COUNT] = {"GET", "PUT", "POST",
                                                   "PATCH", "DELETE"};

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
