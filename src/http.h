#ifndef _HTTP_H
#define _HTTP_H

#define HTTP_METHOD_COUNT 5
#define HTTP_LINE_FEED "\r\n"
#define DOUBLE_HTTP_LINE_FEED "\r\n\r\n"

typedef enum { GET, PUT, POST, PATCH, DELETE } http_methods;

extern const char* all_http_methods[HTTP_METHOD_COUNT];

#endif  // !_HTTP_H
