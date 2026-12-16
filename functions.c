#include "functions.h"
#include "raylib.h"
#include <stdlib.h>
#include <time.h>

extern int screenWidth;
extern Font fontTtf;

int randNum(unsigned int min, unsigned int max)
{
  srand(time(NULL));
  const unsigned short int num = rand() % (max - min + 1) + min;

  return num;
}

void textAlign(const char *text, struct Text *t)
{
  t->width = MeasureTextEx(fontTtf, text, t->fsize, 0).x;
  t->x = screenWidth / 2 - t->width / 2;
}
