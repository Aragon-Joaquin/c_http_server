#ifndef _TYPES_H
#define _TYPES_H

#include "internal/request.h"
#include "internal/response.h"

typedef void (*http_func)(http_request* req, http_response* res);

#endif
