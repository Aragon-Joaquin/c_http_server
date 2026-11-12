DIST_FOLDER:="./build"
WARN_FLAGS:=-Wall -Wextra -Wpedantic -Wswitch-enum -Wshadow -Wfloat-equal -Winit-self -Wpointer-arith

GDB_PORT:=12344


build:
	@mkdir -p $(DIST_FOLDER)
	@gcc main.c ./src/*.c -o $(DIST_FOLDER)/server $(WARN_FLAGS) -std=c11 -D_POSIX_C_SOURCE=200809L

debug: 
	@gcc main.c ./src/*.c -o $(DIST_FOLDER)/server $(WARN_FLAGS) -std=c11 -g
	 # @gdbserver localhost:$(GDB_PORT) $(DIST_FOLDER)/server
	@gdb -tui $(DIST_FOLDER)/server


curl-post:
	@curl -X POST localhost:8080 \
     -H "Content-Type: text/plain" \
     -d "ALL MY FEARS SCREAM IM THE NEXT ONE"
test:
	@echo "not implemented"

clean:
	@rm -rf $(DIST_FOLDER)


all: clean test build

.PHONY: all clean test build debug
