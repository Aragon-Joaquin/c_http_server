#ifndef _TYPES_H
#define _TYPES_H

#include "request.h"
#include "response.h"

typedef void (*http_func)(http_request* req, http_response* res);

#endif
