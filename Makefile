CC      = gcc
STD     = -std=c11
INC     = -Iinclude
SRCS    = $(wildcard src/*.c)
DBG_OBJ = $(patsubst src/%.c,build/debug/%.o,$(SRCS))
REL_OBJ = $(patsubst src/%.c,build/release/%.o,$(SRCS))

DBG_FLAGS = $(STD) -Wall -Wextra -g -O0 $(INC)
REL_FLAGS = $(STD) -Wall -Wextra -O1 -s $(INC)

.PHONY: all debug release clean

all: debug release

debug: bin/app_debug
release: bin/app_release

bin/app_debug: $(DBG_OBJ) | bin data logs
	$(CC) $(DBG_FLAGS) -o $@ $^

bin/app_release: $(REL_OBJ) | bin data logs
	$(CC) $(REL_FLAGS) -o $@ $^

build/debug/%.o: src/%.c | build/debug
	$(CC) $(DBG_FLAGS) -c $< -o $@

build/release/%.o: src/%.c | build/release
	$(CC) $(REL_FLAGS) -c $< -o $@

bin build/debug build/release data logs:
	mkdir -p $@

clean:
	rm -rf build bin/app_debug bin/app_release
