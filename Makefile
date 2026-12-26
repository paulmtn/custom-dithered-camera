CFLAGS := -Wall -Wextra
all: dither.so

dither.so: dither.c
	gcc -O3 -shared -fPIC dither.c -o dither.so $(CFLAGS)
