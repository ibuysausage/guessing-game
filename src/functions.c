#include "functions.h"
#include "raylib.h"
#include <stdlib.h>
#include <time.h>

extern int screenWidth;
extern int screenHeight;
extern Font fontTtf;

int randNum(unsigned int min, unsigned int max)
{
  srand(time(NULL));
  const unsigned short int num = rand() % (max - min + 1) + min;

  return num;
}

void centerText(const char *text, struct Text *t)
{
  t->width = MeasureTextEx(fontTtf, text, t->fsize, 0).x;
  t->height = MeasureTextEx(fontTtf, text, t->fsize, 0).y;
  t->pos.x = (screenWidth / 2.0f - t->width / 2.0f) + (t->offsetX);
  t->pos.y = (screenHeight / 2.0f - t->height / 2.0f) + (t->offsetY);
}
