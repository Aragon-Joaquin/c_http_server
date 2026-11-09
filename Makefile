DIST_FOLDER:="./build"
WARN_FLAGS:=-Wall -Wextra -Wpedantic -Wswitch-enum -Wshadow -Wfloat-equal -Winit-self -Wpointer-arith

build:
	@mkdir -p $(DIST_FOLDER)
	@gcc main.c ./src/*.c -o $(DIST_FOLDER)/server -std=c11 $(WARN_FLAGS)

test:
	@echo "not implemented"

clean:
	@rm -rf $(DIST_FOLDER)


all: clean test build

.PHONY: all clean test build
