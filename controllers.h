#ifndef CONTROLLERS_H
#define CONTROLLERS_H

#include "src/api.h"

void post_root(Request* _, ResponseWriter* res);
void get_health(Request* _, ResponseWriter* res);
void get_health_status(Request* _, ResponseWriter* res);

#endif
