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
void draw(void);

unsigned short int guess = 0;
unsigned int attempts = 0;
unsigned int attemptsLow = UINT_MAX;
unsigned int letterCount = 0;
unsigned int rangeCount = 0;
int screenWidth = 550;
int screenHeight = 550;
char input[MAX_LETTER_COUNT + 1] = "\0";
char rangeInput[11];
char buf[2048];
char buf1[2048];
bool mouseOnText = false;
bool win = false;
bool askRange = true;
Rectangle inputBox;
Font fontTtf;
struct Text Prompt;
struct Text Input;
struct Text Replay;
struct Text AttemptsLow;
struct Text Attempts;
struct Text Range;
struct Text RangePrompt;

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
  centerText(Prompt.text, &Prompt);

  Input.color = CTP_CRUST;
  Input.fsize = 45;

  Replay.text = "Replay?";
  Replay.color = DARKGRAY;
  Replay.fsize = 45;
  Replay.offsetY = +100;
  centerText(Replay.text, &Replay);

  Attempts.color = CTP_TEXT;
  Attempts.fsize = 45;
  Attempts.offsetY = -100;

  AttemptsLow.color = CTP_MAUVE;
  AttemptsLow.fsize = 45;
  AttemptsLow.offsetY = -50;

  Range.color = CTP_MAUVE;
  Range.fsize = 45;
  Range.offsetY = 50;

  RangePrompt.color = CTP_MAUVE;
  RangePrompt.fsize = 45;
  RangePrompt.text = "Input Range(min-max):";

  fontTtf = LoadFontEx("assets/JetBrainsMonoNerdFont-Regular.ttf", Prompt.fsize, NULL, 0);

  while(!WindowShouldClose())
    {
      screenWidth = GetScreenWidth();
      screenHeight = GetScreenHeight();

      int key = GetCharPressed();

      while(key > 0 && askRange)
        {
          if(rangeCount <= 10)
            {
              rangeInput[rangeCount] = (char)key;
              rangeInput[rangeCount + 1] = '\0';
              rangeCount++;
            }

          key = GetCharPressed();
        }

      if(IsKeyPressed(KEY_BACKSPACE))
        {
          if(rangeCount != 0)
            {
              rangeCount--;
              rangeInput[rangeCount] = '\0';
            }
        }

      Range.text = rangeInput;

      if(IsKeyPressed(KEY_ENTER))
        {
          askRange = false;
        }

      while(key > 0)
        {
          if(key >= 48 && key <= 57 && letterCount < MAX_LETTER_COUNT
             && win == false)
            {
              input[letterCount] = (char)key;
              input[letterCount + 1] = '\0';
              letterCount++;
            }

          key = GetCharPressed();
        }

      if(IsKeyPressed(KEY_BACKSPACE))
        {
          if(letterCount != 0)
            {
              letterCount--;
              input[letterCount] = '\0';
            }
        }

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
                  fgets(buf, sizeof(buf), attemptStream);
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

          centerText(Prompt.text, &Prompt);

          input[0] = '\0';
          letterCount = 0;
        }

      sprintf(buf, "Attempts: %d", attempts);
      Attempts.text = buf;
      centerText(Attempts.text, &Attempts);

      sprintf(buf1, "Low-Score: %u", attemptsLow);
      AttemptsLow.text = buf1;
      centerText(AttemptsLow.text, &AttemptsLow);

      // x & width are NOT changed if window is resized
      // Only if ENTER is pressed
      centerText(Prompt.text, &Prompt);
      centerText(Replay.text, &Replay);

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
  mouseOnText = false;
  win = false;
  Prompt.text = "Guess!";
  Prompt.color = CTP_MAUVE;
  centerText(Prompt.text, &Prompt);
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

void draw(void)
{
  BeginDrawing();

  ClearBackground(CTP_MANTLE);

  if(askRange)
    {
      centerText(RangePrompt.text, &RangePrompt);
      centerText(Range.text, &Range);
      DrawTextEx(fontTtf, RangePrompt.text, RangePrompt.pos, RangePrompt.fsize, 0, RangePrompt.color);
      DrawTextEx(fontTtf, Range.text, Range.pos, Range.fsize, 0, Range.color);
    }
  else
    {
      if(!win)
        DrawRectangleRec(inputBox, CTP_OVERLAY2);

      DrawTextEx(fontTtf, Prompt.text, Prompt.pos, Prompt.fsize, 0, Prompt.color);

      centerText(input, &Input);
      Input.pos.x = inputBox.x + (inputBox.width / 2.0f - Input.width / 2.0f);
      Input.pos.y = inputBox.y + (inputBox.height / 2.0f - Input.height / 2.0f);

      DrawTextEx(fontTtf, input, Input.pos, Input.fsize, 0, Input.color);

      if(win)
        {
          DrawTextEx(fontTtf, TextFormat("%s", Prompt.text), Prompt.pos, Prompt.fsize, 0, Prompt.color);

          DrawTextEx(fontTtf, Attempts.text, Attempts.pos, Attempts.fsize, 0, Attempts.color);
          DrawTextEx(fontTtf, AttemptsLow.text, AttemptsLow.pos, AttemptsLow.fsize, 0, AttemptsLow.color);

          centerText(Replay.text, &Replay);
          Replay.pos.x = inputBox.x + (inputBox.width / 2.0f - Replay.width / 2.0f);
          Replay.pos.y = inputBox.y + (inputBox.height / 2.0f - Replay.height / 2.0f);

          if(mouseOnText == true)
            DrawTextEx(fontTtf, Replay.text, Replay.pos, Prompt.fsize, 0, CTP_PEACH);
          else
            DrawTextEx(fontTtf, Replay.text, Replay.pos, Prompt.fsize, 0, CTP_OVERLAY0);
        }
    }

  EndDrawing();
}
