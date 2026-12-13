#include "functions.h"
#include <stdlib.h>
#include <time.h>

int randNum(unsigned int min, unsigned int max)
{
  srand(time(NULL));
  const unsigned short int num = rand() % (max - min + 1) + min;

  return num;
}
