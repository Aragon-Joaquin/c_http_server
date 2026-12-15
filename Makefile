DIST_FOLDER:="./build"
FILES_TARGET:=main.c controllers.c middlewares.c ./src/*.c ./src/internal/*.c 
WARN_FLAGS:=-Wall -Wextra -Wpedantic -Wswitch-enum -Wshadow -Wfloat-equal -Winit-self -Wpointer-arith -Werror
EXTRA_FLAGS:=-std=c11 -D_POSIX_C_SOURCE=200809L

LOAD_CONCURRENT:=10
LOAD_REQUESTS:=1000
LOAD_URL:=http://127.0.0:8081

GDB_PORT:=12344

build:
	@mkdir -p $(DIST_FOLDER)
	@gcc $(FILES_TARGET) -o $(DIST_FOLDER)/server $(WARN_FLAGS) $(EXTRA_FLAGS)

debug:
	@gcc $(FILES_TARGET) -o $(DIST_FOLDER)/server $(WARN_FLAGS) $(EXTRA_FLAGS) -g

gprof:
	@gcc $(FILES_TARGET) -o $(DIST_FOLDER)/server $(WARN_FLAGS) $(EXTRA_FLAGS) -pg -g
	@./$(DIST_FOLDER)/server

gprof-out: 
	@gprof -p $(DIST_FOLDER)/server gmon.out > profile_report.txt

run: build
	@./$(DIST_FOLDER)/server


gdb: debug
	 # @gdbserver localhost:$(GDB_PORT) $(DIST_FOLDER)/server
	@gdb -tui $(DIST_FOLDER)/server

valgrind: debug
	@valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --log-file=valgrind-out.txt $(DIST_FOLDER)/server

curl-post:
	@echo "" #newline run
	@curl -X POST localhost:8081 -i \
     -H "Content-Type: text/plain" \
     -d "ALL MY FEARS SCREAM IM THE NEXT ONE"

test:
	@echo "not implemented"

oha:
	@echo "=== GET /health ==="
	# --disable-keepalive
	@oha -c $(LOAD_CONCURRENT) -n $(LOAD_REQUESTS)  $(LOAD_URL)/health

oha-post:
	@echo "=== POST / ==="
	@oha -c $(LOAD_CONCURRENT) -n $(LOAD_REQUESTS) -m POST -d "hello world" $(LOAD_URL)/

clean:
	@rm -rf $(DIST_FOLDER)


all: clean test build run

.PHONY: all clean test build gprof gprof-out debug gdb valgrind run load oha oha-post 
