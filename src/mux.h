#ifndef _MUX_H
#define _MUX_H

#include "internal/middleware.h"
#include "internal/types.h"
#include "server.h"

void get(CreoServer* r, char* pattern, CreoFunc f);
void put(CreoServer* r, char* pattern, CreoFunc f);
void post(CreoServer* r, char* pattern, CreoFunc f);
void patch(CreoServer* r, char* pattern, CreoFunc f);
void delete (CreoServer* r, char* pattern, CreoFunc f);
void middleware(CreoServer* r, char* pattern, MiddlewareFunc f);
#endif
