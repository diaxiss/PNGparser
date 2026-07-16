CC = gcc
CFLAGS = -Wall -Wextra -Werror -g

editor.out: src/*.c
	$(CC) $(CFLAGS) src/*.c -o bin/editor.out -lz