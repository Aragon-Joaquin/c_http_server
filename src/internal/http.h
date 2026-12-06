#ifndef _HTTP_H
#define _HTTP_H

#define HTTP_LINE_FEED "\r\n"
#define DOUBLE_HTTP_LINE_FEED "\r\n\r\n"

#define HTTP_METHOD_COUNT 5
typedef enum { GET, PUT, POST, PATCH, DELETE } http_methods;
// extern const char* all_http_methods[HTTP_METHOD_COUNT];

typedef enum {
  OK = 200,
  NOT_FOUND = 404,
  INTERNAL_SERVER_ERROR = 500,
} status_codes;

char* get_status_code_desc(status_codes s);
http_methods get_method_by_string(char* method);
const char* get_http_method(http_methods s);

#endif  // !_HTTP_H
