.PHONY: build run clean
GAME ?= sandbox
CC = gcc
CFLAGS = -Wall -Wextra -std=c11
INCLUDES = -Iinclude -Ithird_party/SDL2/include
LIBS = -Lthird_party/SDL2/lib -lmingw32 -lSDL2main -lSDL2
OUT = ./build/tinygame

ENGINE_SRC = src/core/*.c src/assets/*.c src/platform/sdl/*.c src/world/*.c src/utils/*.c src/components/*.c
GAME_SRC = $(shell find games/$(GAME) -name "*.c")


build:
	@echo "Building game: $(GAME)"
	@mkdir -p build
	$(CC) $(CFLAGS) \
	$(GAME_SRC)  \
	$(ENGINE_SRC) -o $(OUT) \
	$(INCLUDES) $(LIBS)

	cp third_party/SDL2/bin/SDL2.dll build/

run:
	$(OUT)

clean:
	rm -f $(OUT)