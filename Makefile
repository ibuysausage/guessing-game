CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -g

RAYLIB ?= ./raylib-6.2/src/

FILES = guess

all: $(FILES)

clean:
	rm -rf $(FILES)

guess: main.c functions.c functions.h catppuccin.c catppuccin.h
	$(CC) -o guess main.c functions.c catppuccin.c $(CFLAGS) -I $(RAYLIB) -L $(RAYLIB) -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
