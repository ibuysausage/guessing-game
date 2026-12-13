#include "functions.h"
#include <stdlib.h>
#include <time.h>

extern int screenWidth;

int randNum(unsigned int min, unsigned int max)
{
  srand(time(NULL));
  const unsigned short int num = rand() % (max - min + 1) + min;

  return num;
}

void textAlign(const char *text)
{
  Prompt.width = MeasureText(text, Prompt.fsize);
  Prompt.x = screenWidth / 2 - Prompt.width / 2;
}
