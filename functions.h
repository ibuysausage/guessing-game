#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "raylib.h"

struct Text
{
  int x, y, fsize, width;
  const char *promptText;
  Color promptColor;
};

extern struct Text Prompt;

// Random Number seeded min, max
int randNum(unsigned int min, unsigned int max);

// Sets width & finds x to center text
void textAlign(const char *text, struct Text *t);

#endif
