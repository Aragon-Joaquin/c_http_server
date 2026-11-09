
#ifndef _HTTP_H
#define _HTTP_H

#define HTTP_METHODS_COUNT 5

typedef enum { GET, PUT, POST, PATCH, DELETE } http_methods;

extern const http_methods http_methods_mapped[HTTP_METHODS_COUNT];

#endif  // !_HTTP_H
