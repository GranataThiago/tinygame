.PHONY: build run clean
build:
	gcc -Wall -Wextra -std=c11 \
	games/sandbox/main.c  \
	src/core/*.c src/assets/*.c src/platform/sdl/*.c src/world/*.c src/utils/*.c src/components/*.c -o ./build/tinygame \
	-Iinclude -Ithird_party/SDL2/include -Lthird_party/SDL2/lib -lmingw32 -lSDL2main -lSDL2

	cp third_party/SDL2/bin/SDL2.dll build/

run:
	./build/tinygame

clean:
	rm ./build/tinygame