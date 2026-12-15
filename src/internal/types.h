#ifndef _TYPES_H
#define _TYPES_H

#include "request.h"
#include "response.h"

typedef void (*CreoFunc)(Request* req, ResponseWriter* res);

#endif
