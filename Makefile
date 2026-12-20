CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -g

RAYLIB ?= ./raylib-6.2/src/

FILES = guess

all: $(FILES)

clean:
	rm -rf $(FILES)

guess: src/main.c src/functions.c src/functions.h src/catppuccin.c src/catppuccin.h
	$(CC) -o guess src/main.c src/functions.c src/catppuccin.c $(CFLAGS) -I $(RAYLIB) -L $(RAYLIB) -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
