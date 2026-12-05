#ifndef _MUX_H
#define _MUX_H

#include "internal/middleware.h"
#include "server.h"

void get(creo_server* r, char* pattern, http_func f);
void put(creo_server* r, char* pattern, http_func f);
void post(creo_server* r, char* pattern, http_func f);
void patch(creo_server* r, char* pattern, http_func f);
void delete (creo_server* r, char* pattern, http_func f);
void middleware(creo_server* r, char* pattern, middleware_func f);
#endif
