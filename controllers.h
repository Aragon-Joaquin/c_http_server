#ifndef CONTROLLERS_H
#define CONTROLLERS_H

#include "src/internal/request.h"
#include "src/internal/response.h"

void post_root(http_request* _, http_response* res);
void get_health(http_request* _, http_response* res);
void get_health_status(http_request* _, http_response* res);

#endif
