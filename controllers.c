#include "src/api.h"

#define UNUSED(x) (void)(x)

void post_root(http_request* req, http_response* res) {
  UNUSED(req);
  char* message = "Hello, World!";
  write_body(res, message, TEXT_PLAIN);
}

void get_health(http_request* req, http_response* res) {
  UNUSED(req);
  char* html = "<h1>hi, server is up!</h1>";
  write_body(res, html, TEXT_HTML);
}

void get_health_status(http_request* req, http_response* res) {
  UNUSED(req);
  char* html = "<h1>idk i lied server is down</h1>";
  write_body(res, html, TEXT_HTML);
}
