// TODO: make textAlign also do height
// TODO: *VERY LOW PRIORITY* make low score encrypted some how

#include "catppuccin.h"
#include "functions.h"
#include "raylib.h"
#include <iso646.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_LETTER_COUNT 3

void reset(int screenWidth, unsigned short int *num);
void saveLow(void);
void draw(void);

unsigned short int guess = 0;
unsigned int attemps = 0;
unsigned int attemptLow = UINT_MAX;
unsigned int letterCount = 0;
int screenWidth = 500;
int screenHeight = 500;
char input[MAX_LETTER_COUNT + 1] = "\0";
char buf[2048];
bool mouseOnText = false;
bool win = false;
bool askRange = true;
Rectangle inputBox;
Rectangle replayBox;
Font fontTtf;
struct Text Prompt;
struct Text Replay;

FILE *attemptStream;

int main(void)
{
  unsigned short int num = randNum(1, 100);
  char *endptr;

  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  SetTargetFPS(60);

  InitWindow(screenWidth, screenHeight, "GuessingGame");
  SetWindowMinSize(screenWidth, screenHeight);

  Prompt.text = "Guess!";
  Prompt.color = CTP_MAUVE;
  Prompt.fsize = 45;
  Prompt.width = MeasureText(Prompt.text, Prompt.fsize);
  Prompt.x = screenWidth / 2 - Prompt.width / 2;
  Prompt.y = 100;

  Replay.text = "Replay?";
  Replay.color = DARKGRAY;
  Replay.fsize = 45;
  Replay.width = MeasureText(Replay.text, Replay.fsize);
  Replay.x = screenWidth / 2 - Replay.width / 2;
  Replay.y = 370;

  fontTtf
      = LoadFontEx("JetBrainsMonoNerdFont-Regular.ttf", Prompt.fsize, NULL, 0);

  while(!WindowShouldClose())
    {
      screenWidth = GetScreenWidth();
      screenHeight = GetScreenHeight();

      int key = GetCharPressed();

      while(key > 0)
        {
          if(letterCount < MAX_LETTER_COUNT && win == false)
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
              attemps++;
            }
          else if(guess < num && guess != 0)
            {
              Prompt.text = "Too Low!";
              Prompt.color = CTP_YELLOW;
              attemps++;
            }
          else if(guess == num)
            {
              Prompt.text = "You Win!";
              Prompt.color = CTP_GREEN;
              win = true;
              attemps++;

              FILE *attemptStream;
              const char *home = getenv("HOME");
              char path[50];
              sprintf(path, "%s/.cache/guess-low.txt", home);

              if(access(path, F_OK) == 0)
                {
                  attemptStream = fopen(path, "r");
                  fgets(buf, sizeof(buf), attemptStream);
                  attemptLow = strtol(buf, &endptr, 10);
                  fclose(attemptStream);
                }

              if(attemps < attemptLow)
                {
                  attemptLow = attemps;
                  saveLow();
                }
            }
          else
            {
              Prompt.text = "Guess!";
              Prompt.color = CTP_MAUVE;
            }

          textAlign(Prompt.text, &Prompt);

          input[0] = '\0';
          letterCount = 0;
        }

      // x & width are NOT changed if window is resized
      // Only if ENTER is pressed
      textAlign(Prompt.text, &Prompt);
      textAlign(Replay.text, &Replay);

      // 2/4 of screen or smth.
      inputBox = (Rectangle){ screenWidth / 2.0f - screenWidth / 4.0f, 370,
                              screenWidth * 2.0f / 4.0f, 50 };

      textAlign(Replay.text, &Replay);
      replayBox = (Rectangle){ Replay.x - 20, 370, Replay.width + 40, 50 };

      if(CheckCollisionPointRec(GetMousePosition(), inputBox))
        mouseOnText = true;
      else
        mouseOnText = false;

      if(mouseOnText == true && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        reset(screenWidth, &num);

      draw();
    }

  UnloadFont(fontTtf);

  CloseWindow();
  return 0;
}

void reset(int screenWidth, unsigned short int *num)
{
  *num = randNum(1, 100);
  guess = 0;
  attemps = 0;
  letterCount = 0;
  mouseOnText = false;
  win = false;
  Prompt.text = "Guess!";
  Prompt.color = CTP_MAUVE;
  Prompt.x = screenWidth / 2 - Prompt.width / 2;
  Prompt.y = 100;
  textAlign(Prompt.text, &Prompt);
}

void saveLow(void)
{
  const char *home = getenv("HOME");
  char path[50];
  sprintf(path, "%s/.cache/guess-low.txt", home);

  attemptStream = fopen(path, "w");
  fprintf(attemptStream, "%d\n", attemptLow);
  fclose(attemptStream);
}

void draw(void)
{
  // TODO: optimize this
  const char *attemptText = TextFormat("Attempts: %d", attemps);
  const char *attemptHighText = TextFormat("Low-Score: %u", attemptLow);
  int attemptHighWidth
      = MeasureTextEx(fontTtf, attemptHighText, Prompt.fsize, 0).x;
  int attemptWidth = MeasureTextEx(fontTtf, attemptText, Prompt.fsize, 0).x;
  int attemptHighX = screenWidth / 2 - attemptHighWidth / 2;
  int attemptX = screenWidth / 2 - attemptWidth / 2;

  BeginDrawing();

  ClearBackground(CTP_MANTLE);
  if(!win)
    DrawRectangleRec(inputBox, CTP_OVERLAY2);

  DrawTextEx(fontTtf, input, (Vector2){ inputBox.x + 5, inputBox.y + 5 },
             Prompt.fsize, 0, CTP_TEXT);

  DrawTextEx(fontTtf, TextFormat("%s", Prompt.text),
             (Vector2){ Prompt.x, Prompt.y }, Prompt.fsize, 0, Prompt.color);

  if(win)
    {
      DrawRectangleRec(replayBox, CTP_SURFACE0);
      DrawTextEx(fontTtf, TextFormat("%s", Prompt.text),
                 (Vector2){ Prompt.x, Prompt.y }, Prompt.fsize, 0,
                 Prompt.color);

      textAlign(attemptText, &Prompt);
      DrawTextEx(fontTtf, attemptText, (Vector2){ attemptX, Prompt.y + 50 },
                 Prompt.fsize, 0, CTP_TEXT);
      textAlign(attemptHighText, &Prompt);
      DrawTextEx(fontTtf, attemptHighText,
                 (Vector2){ attemptHighX, Prompt.y + 100 }, Prompt.fsize, 0,
                 CTP_MAUVE);

      textAlign(Replay.text, &Replay);
      if(mouseOnText == true)
        DrawTextEx(fontTtf, Replay.text, (Vector2){ Replay.x, inputBox.y },
                   Prompt.fsize, 0, CTP_PEACH);
      else
        DrawTextEx(fontTtf, Replay.text, (Vector2){ Replay.x, inputBox.y },
                   Prompt.fsize, 0, CTP_OVERLAY0);
    }

  EndDrawing();
}
