#include <stdio.h>
#include <string.h>

#include "src/types.h"

void post_root(http_request* _, http_response* res) {
  char* message = "Hello, World!";
  body_concat(res->body, message, strlen(message));
  header_add(res->headers, "Content-Length", "13");
  header_add(res->headers, "Content-Type", "text/plain");
}

void get_health(http_request* _, http_response* res) {
  char* html = "<h1>hi, server is up!</h1>";
  char html_len[3];
  size_t len = strlen(html);
  sprintf(html_len, "%d", len);

  body_concat(res->body, html, len);
  header_add(res->headers, "Content-Length", html_len);
  header_add(res->headers, "Content-Type", "text/plain");
}

void get_health_status(http_request* _, http_response* res) {
  char* html = "<h1>idk i lied server is down</h1>";
  char html_len[3];
  size_t len = strlen(html);
  sprintf(html_len, "%d", len);

  body_concat(res->body, html, len);
  header_add(res->headers, "Content-Length", html_len);
  header_add(res->headers, "Content-Type", "text/plain");
}
