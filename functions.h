#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "raylib.h"

typedef struct Text
{
  Vector2 pos;
  int fsize, width, height;
  int offsetX, offsetY;
  const char *text;
  Color color;
} Text;

extern struct Text;

// Random Number seeded min, max
int randNum(unsigned int min, unsigned int max);

// Centers text in window with struct Text offsets
void centerText(const char *text, struct Text *t);

#endif
