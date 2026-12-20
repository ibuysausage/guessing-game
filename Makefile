CC = gcc
CFLAGS = -std=c99 -Wall -Werror -Wextra -g
LDLIBS = $(shell pkg-config --libs raylib)
CFLAGS += $(shell pkg-config --cflags raylib)

FILES = guess

all: $(FILES)

clean:
	rm -rf $(FILES)

guess: src/main.c src/functions.c src/functions.h src/catppuccin.c src/catppuccin.h
	$(CC) -o $@ $^  $(CFLAGS) $(LDLIBS)
