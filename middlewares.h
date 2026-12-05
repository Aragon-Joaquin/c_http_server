#ifndef MIDDLEWARES_H
#define MIDDLEWARES_H

#include "src/api.h"

int middleware_first(Request* req, ResponseWriter* res, Next n);
int middleware_second(Request* req, ResponseWriter* res, Next n);

#endif
