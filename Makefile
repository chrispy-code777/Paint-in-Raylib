CC = gcc
CFLAGS = -std=c11 -Wall -I./raylib/src
LIBS = ./raylib/src/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11

paint: main.c
	$(CC) $(CFLAGS) main.c -o paint $(LIBS)

run: paint
	./paint
