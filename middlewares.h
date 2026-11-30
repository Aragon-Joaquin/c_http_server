#ifndef MIDDLEWARES_H
#define MIDDLEWARES_H

#include "src/api.h"

void middleware_first(http_request* req, http_response* res);
void middleware_second(http_request* req, http_response* res);

#endif
