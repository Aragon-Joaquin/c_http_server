- [ ] make a real server with this
- [ ] timeout keepalive connections from more than 60 minutes (add a option to make it less or never)
- [ ] make a folder of headers which each has a .c file that contains their types (enum { plain_text, json, binary } content_type_values) and a getter + setter
- [ ] when passing 2 headers, the unknown_headers** will have 2 of the same value @priority(medium)
- [ ] make request via LAN
- [ ] make more middlewares
    - [ ] Rate limiter
    - [ ] CORS
    - [ ] A better logging (ip, time, path & method)
- [ ] add a void* to `CreoContext` for passing information via middlewares like golang
- [ ] implement http 2.0
- [ ] encrypt/compress data https://www.openssl.org/ (HTTPS)
- [ ] add circular buffers
- [ ] add utils
    - [ ] json send (encode)
    - [ ] json receive (decode)
    - [ ] limit http body
    - [ ] get param
    - [ ] extract url params
- [ ] make private some types and only use the api.h on the client
- [ ] only use a header file (api.h -> creo.h) in the client
- [ ] expand status code descriptions (boring!) in http.c
- [ ] upgrade to pools:
```c
// pool of file descriptors. first element is for the server
struct pollfd fds[MAX_CLIENTS + 1];
int nfds = 1;
fds[0].fd = s_fd;
fds[0].events = POLLIN;
```

## Archive

- [x] add a keepalive connection support
- [x] benchmark with oha/vegeta and improvements
- [x] make middlewares styled as golang (from "/" > "/health" > "/health/status") 
- [x] add a next() function argument for the middlewares
- [x] make this into a library
- [x] implement http 1.0
- [x] use valgrind.
- [?] use nob.h? @shelved(Reason: not important)
