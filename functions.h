#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "raylib.h"

struct Text
{
  int x, y, fsize, width;
  char *promptText;
  Color promptColor;
};

extern struct Text Prompt;

int randNum(unsigned int min, unsigned int max);

// Sets text width and x so that it aligns when drawn
void textAlign(char *text);

#endif
