- [ ] use nob.h?
- [ ] benchmark with graphana k6 and improvements
- [ ] use valgrind.
- [ ] make this into a library
- [ ] implement http 1.0
- [ ] implement http 2.0
- [ ] implement/copy/clone a hash map implementation
- [ ] encrypt/compress data https://www.openssl.org/



- [ ] upgrade to pools:

```c
// pool of file descriptors. first element is for the server
struct pollfd fds[MAX_CLIENTS + 1];
int nfds = 1;
fds[0].fd = s_fd;
fds[0].events = POLLIN;
```
