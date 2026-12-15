#ifndef MIDDLEWARES_H
#define MIDDLEWARES_H

#include "src/api.h"

void middleware_first(Request* req, ResponseWriter* res, Next n,
                      CreoContext* ctx);
void middleware_second(Request* req, ResponseWriter* res, Next n,
                       CreoContext* ctx);

#endif
