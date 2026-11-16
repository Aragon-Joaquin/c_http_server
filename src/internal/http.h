#ifndef _HTTP_H
#define _HTTP_H

#define HTTP_METHOD_COUNT 5
#define HTTP_LINE_FEED "\r\n"
#define DOUBLE_HTTP_LINE_FEED "\r\n\r\n"

typedef enum { GET, PUT, POST, PATCH, DELETE } http_methods;

typedef enum {
  OK = 200,
  NOT_FOUND = 404,
  INTERNAL_SERVER_ERROR = 500,
} status_codes;

char* get_status_code_desc(status_codes s);
extern const char* all_http_methods[HTTP_METHOD_COUNT];

#endif  // !_HTTP_H
