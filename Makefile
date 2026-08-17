build:
	@gcc main.c `pkg-config --cflags sdl3` `pkg-config --libs sdl3 sdl3-ttf` -o pong

run: build
	@./pong
