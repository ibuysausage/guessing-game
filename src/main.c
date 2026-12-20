// TODO: *VERY LOW PRIORITY* make low score encrypted some how

#include "catppuccin.h"
#include "functions.h"
#include "raylib.h"
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_LETTER_COUNT 3

void reset(unsigned short int *num);
void saveLow(void);
void runCenterText(void);
void draw(void);

unsigned short int guess = 0;
unsigned int attempts = 0;
unsigned int attemptsLow = UINT_MAX;
unsigned int letterCount = 0;
unsigned int rangeCount = 0;
int screenWidth = 550;
int screenHeight = 550;
int min;
int max;
char input[MAX_LETTER_COUNT + 1] = "\0";
char rangeInput[MAX_LETTER_COUNT + 1] = "\0";
char buf[2048];
char buf1[2048];
bool mouseOnText = false;
bool win = false;
bool askRangeMin = false;
bool askRangeMax = false;
Rectangle inputBox;
Font fontTtf;
Text Prompt;
Text Input;
Text Replay;
Text AttemptsLow;
Text Attempts;
Text RangeMin;
Text RangeMax;
Text RangePromptMin;
Text RangePromptMax;
FILE *attemptStream;

int main(void)
{
  unsigned short int num = randNum(1, 100);
  char *endptr;

  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  SetTargetFPS(120);

  InitWindow(screenWidth, screenHeight, "GuessingGame");
  SetWindowMinSize(screenWidth, screenHeight);

  Prompt.text = "Guess!";
  Prompt.color = CTP_MAUVE;
  Prompt.fsize = 45;
  Prompt.offsetY = -150;

  Input.color = CTP_CRUST;
  Input.fsize = 45;

  Replay.text = "Replay?";
  Replay.color = DARKGRAY;
  Replay.fsize = 45;
  Replay.offsetY = +100;

  Attempts.color = CTP_TEXT;
  Attempts.fsize = 45;
  Attempts.offsetY = -100;

  AttemptsLow.color = CTP_MAUVE;
  AttemptsLow.fsize = 45;
  AttemptsLow.offsetY = -50;

  RangeMin.color = CTP_MAUVE;
  RangeMin.fsize = 45;
  RangeMin.offsetY = 50;

  RangeMax.color = CTP_MAUVE;
  RangeMax.fsize = 45;
  RangeMax.offsetY = 50;

  RangePromptMin.color = CTP_MAUVE;
  RangePromptMin.fsize = 45;
  RangePromptMin.text = "Input Range(min):";

  RangePromptMax.color = CTP_MAUVE;
  RangePromptMax.fsize = 45;
  RangePromptMax.text = "Input Range(max):";

  fontTtf = LoadFontEx("resources/JetBrainsMonoNerdFont-Regular.ttf", Prompt.fsize, NULL, 0);

  while(!WindowShouldClose())
    {
      screenWidth = GetScreenWidth();
      screenHeight = GetScreenHeight();

      int key = GetCharPressed();
      if(askRangeMin || askRangeMax)
        {
          while(key > 0)
            {
              if(key >= 48 && key <= 57 && rangeCount < MAX_LETTER_COUNT)
                {
                  rangeInput[rangeCount] = (char)key;
                  rangeInput[rangeCount + 1] = '\0';
                  rangeCount++;
                }
              key = GetCharPressed();
            }

          if(IsKeyPressed(KEY_BACKSPACE) && rangeCount > 0)
            rangeInput[--rangeCount] = '\0';

          RangeMin.text = rangeInput;
          RangeMax.text = rangeInput;

          if(IsKeyPressed(KEY_ENTER) && rangeCount > 0)
            {
              if(askRangeMin)
                {
                  min = strtol(rangeInput, &endptr, 10);
                  RangeMin.text = rangeInput;
                  askRangeMin = false;
                  askRangeMax = true;
                }
              else if(askRangeMax)
                {
                  max = strtol(rangeInput, &endptr, 10);
                  RangeMax.text = rangeInput;
                  askRangeMax = false;
                }

              rangeInput[0] = '\0';
              rangeCount = 0;
            }

          num = randNum(min, max);
        }
      else
        {
          while(key > 0)
            {
              if(key >= 48 && key <= 57 && letterCount < MAX_LETTER_COUNT)
                {
                  input[letterCount] = (char)key;
                  input[letterCount + 1] = '\0';
                  letterCount++;
                }
              key = GetCharPressed();
            }

          if(IsKeyPressed(KEY_BACKSPACE) && letterCount > 0)
            input[--letterCount] = '\0';

          if(IsKeyPressed(KEY_ENTER))
            {
              guess = strtol(input, &endptr, 10);

              if(guess > num)
                {
                  Prompt.text = "Too High!";
                  Prompt.color = CTP_RED;
                  attempts++;
                }
              else if(guess < num && guess != 0)
                {
                  Prompt.text = "Too Low!";
                  Prompt.color = CTP_YELLOW;
                  attempts++;
                }
              else if(guess == num)
                {
                  Prompt.text = "You Win!";
                  Prompt.color = CTP_GREEN;
                  win = true;
                  attempts++;

                  FILE *attemptStream;
                  const char *home = getenv("HOME");
                  char path[50];
                  sprintf(path, "%s/.cache/guess-low.txt", home);

                  if(access(path, F_OK) == 0)
                    {
                      attemptStream = fopen(path, "r");
                      if(fgets(buf, sizeof(buf), attemptStream) == NULL)
                        exit(1);
                      attemptsLow = strtol(buf, &endptr, 10);
                      fclose(attemptStream);
                    }

                  if(attempts < attemptsLow)
                    {
                      attemptsLow = attempts;
                      Attempts.color = CTP_MAUVE;
                      saveLow();
                    }
                }
              else
                {
                  Prompt.text = "Guess!";
                  Prompt.color = CTP_MAUVE;
                }

              input[0] = '\0';
              letterCount = 0;
            }
        }

      sprintf(buf, "Attempts: %d", attempts);
      Attempts.text = buf;

      sprintf(buf1, "Low-Score: %u", attemptsLow);
      AttemptsLow.text = buf1;

      // 2/4 of screen or smth.
      inputBox = (Rectangle){ screenWidth / 3.0f,
                              screenHeight * 2.0f / 3.0f,
                              screenWidth / 3.0f, 50 };

      if(CheckCollisionPointRec(GetMousePosition(), inputBox))
        mouseOnText = true;
      else
        mouseOnText = false;

      if(mouseOnText == true && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        reset(&num);

      draw();
    }

  UnloadFont(fontTtf);

  CloseWindow();
  return 0;
}

void reset(unsigned short int *num)
{
  *num = randNum(1, 100);
  guess = 0;
  attempts = 0;
  letterCount = 0;
  rangeCount = 0;
  mouseOnText = false;
  win = false;
  Prompt.text = "Guess!";
  Prompt.color = CTP_MAUVE;
}

void saveLow(void)
{
  const char *home = getenv("HOME");
  char path[50];
  sprintf(path, "%s/.cache/guess-low.txt", home);

  attemptStream = fopen(path, "w");
  fprintf(attemptStream, "%d\n", attemptsLow);
  fclose(attemptStream);
}

void runCenterText(void)
{
  centerText(Attempts.text, &Attempts);
  centerText(AttemptsLow.text, &AttemptsLow);
  centerText(Prompt.text, &Prompt);
  centerText(RangeMin.text, &RangeMin);
  centerText(RangeMax.text, &RangeMax);
  centerText(RangePromptMin.text, &RangePromptMin);
  centerText(RangePromptMax.text, &RangePromptMax);

  centerText(input, &Input);
  Input.pos.x = inputBox.x + (inputBox.width / 2.0f - Input.width / 2.0f);
  Input.pos.y = inputBox.y + (inputBox.height / 2.0f - Input.height / 2.0f);

  centerText(Replay.text, &Replay);
  Replay.pos.x = inputBox.x + (inputBox.width / 2.0f - Replay.width / 2.0f);
  Replay.pos.y = inputBox.y + (inputBox.height / 2.0f - Replay.height / 2.0f);
}

void draw(void)
{
  BeginDrawing();

  ClearBackground(CTP_MANTLE);
  runCenterText();

  if(askRangeMin)
    {
      DrawTextEx(fontTtf, RangePromptMin.text, RangePromptMin.pos, RangePromptMin.fsize, 0, RangePromptMin.color);
      DrawTextEx(fontTtf, RangeMin.text, RangeMin.pos, RangeMin.fsize, 0, RangeMin.color);
    }
  else if(askRangeMax)
    {
      DrawTextEx(fontTtf, RangePromptMax.text, RangePromptMax.pos, RangePromptMax.fsize, 0, RangePromptMax.color);
      DrawTextEx(fontTtf, RangeMax.text, RangeMax.pos, RangeMax.fsize, 0, RangeMax.color);
    }
  else
    {
      if(!win)
        DrawRectangleRec(inputBox, CTP_OVERLAY2);

      DrawTextEx(fontTtf, Prompt.text, Prompt.pos, Prompt.fsize, 0, Prompt.color);
      DrawTextEx(fontTtf, input, Input.pos, Input.fsize, 0, Input.color);

      if(win)
        {
          DrawTextEx(fontTtf, Prompt.text, Prompt.pos, Prompt.fsize, 0, Prompt.color);

          DrawTextEx(fontTtf, Attempts.text, Attempts.pos, Attempts.fsize, 0, Attempts.color);
          DrawTextEx(fontTtf, AttemptsLow.text, AttemptsLow.pos, AttemptsLow.fsize, 0, AttemptsLow.color);

          if(mouseOnText == true)
            DrawTextEx(fontTtf, Replay.text, Replay.pos, Prompt.fsize, 0, CTP_PEACH);
          else
            DrawTextEx(fontTtf, Replay.text, Replay.pos, Prompt.fsize, 0, CTP_OVERLAY0);
        }
    }

  EndDrawing();
}
