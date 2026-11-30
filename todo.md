- [ ] use nob.h?
- [ ] benchmark with graphana k6 and improvements
- [ ] implement http 2.0
- [ ] encrypt/compress data https://www.openssl.org/
- [ ] make middlewares styled as golang (from "/" > "/health" > "/health/status") 
- [ ] add a next() function argument for the middlewares

- [ ] upgrade to pools:

```c
// pool of file descriptors. first element is for the server
struct pollfd fds[MAX_CLIENTS + 1];
int nfds = 1;
fds[0].fd = s_fd;
fds[0].events = POLLIN;
```

## Archive

- [x] make this into a library
- [x] implement http 1.0
- [x] use valgrind.
