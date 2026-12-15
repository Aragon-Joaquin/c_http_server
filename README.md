## http server in c (name in process...)

a nice and cool looking http server in c


  - [beej's the goat](https://beej.us/guide/bgnet/html/)
  - [rfc1945](https://www.rfc-editor.org/info/rfc1945/)
  - [7etsuo/http-server](https://github.com/7etsuo/http-server)
  - and the man-pages-posix


#### How to benchmark

- **Install [oha](https://github.com/hatoo/oha)**.

On Makefile, search for `oha`, `oha-post` & similar entries. Change these if you want.
```Makefile
LOAD_CONCURRENT:=10
LOAD_REQUESTS:=1000
LOAD_URL:=http://127.0.0:8081
```

And run:
```sh
make run 
make oha # in another terminal
```

#### Benchmarks
- On localhost:
    - GET /health:
        - Slowest needs to be <1.5ms
        - Average needs to be <1ms
        - Fastest needs to be <500ms


#### External libraries used:

- Not vendored (install via your package manager or build them):
    - [openssl](https://github.com/openssl/openssl): Encrypt and decrypt data

- Vendored (no need to do anything):
    - None yet

