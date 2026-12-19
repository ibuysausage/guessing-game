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
unsigned int attempts = 0;
unsigned int attemptsLow = UINT_MAX;
unsigned int letterCount = 0;
int screenWidth = 500;
int screenHeight = 500;
char input[MAX_LETTER_COUNT + 1] = "\0";
char buf[2048];
char buf1[2048];
bool mouseOnText = false;
bool win = false;
bool askRange = true;
Rectangle inputBox;
Rectangle replayBox;
Font fontTtf;
struct Text Prompt;
struct Text Input;
struct Text Replay;
struct Text AttemptsLow;
struct Text Attempts;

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

  Input.color = CTP_TEXT;
  Input.fsize = 45;

  Replay.text = "Replay?";
  Replay.color = DARKGRAY;
  Replay.fsize = 45;
  Replay.width = MeasureText(Replay.text, Replay.fsize);
  Replay.x = screenWidth / 2 - Replay.width / 2;
  Replay.y = 370;

  Attempts.fsize = 45;
  Attempts.y = Prompt.y + 50;
  Attempts.color = CTP_TEXT;

  AttemptsLow.fsize = 45;
  AttemptsLow.y = Prompt.y + 100;
  AttemptsLow.color = CTP_MAUVE;

  fontTtf
      = LoadFontEx("JetBrainsMonoNerdFont-Regular.ttf", Prompt.fsize, NULL, 0);

  while(!WindowShouldClose())
    {
      screenWidth = GetScreenWidth();
      screenHeight = GetScreenHeight();

      int key = GetCharPressed();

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

      sprintf(buf, "Attempts: %d", attempts);
      Attempts.text = buf;
      textAlign(Attempts.text, &Attempts);

      sprintf(buf1, "Low-Score: %u", attemptsLow);
      AttemptsLow.text = buf1;
      textAlign(AttemptsLow.text, &AttemptsLow);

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
  attempts = 0;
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
  fprintf(attemptStream, "%d\n", attemptsLow);
  fclose(attemptStream);
}

void draw(void)
{
  BeginDrawing();

  ClearBackground(CTP_MANTLE);
  if(!win)
    DrawRectangleRec(inputBox, CTP_OVERLAY2);

  // Calculate centering text using Vector2 struct
  // Better than text because inputSize can have y and x width and height
  // Making the center for x & y easier to find for input box
  // Other text objects didn't need centing of y/vertically.
  // REMEMBER THE X & Y FOR RECTANGLES IS TOP LEFT X & Y.
  Vector2 inputSize = MeasureTextEx(fontTtf, input, Input.fsize, 0);
  Vector2 inputPos = {
    inputBox.x + (inputBox.width - inputSize.x) / 2.0f, // horizontal center
    inputBox.y + (inputBox.height - inputSize.y) / 2.0f // vertical center
  };

  DrawTextEx(fontTtf, input, inputPos, Input.fsize, 0, Input.color);
  DrawTextEx(fontTtf, TextFormat("%s", Prompt.text),
             (Vector2){ Prompt.x, Prompt.y }, Prompt.fsize, 0, Prompt.color);

  if(win)
    {
      DrawRectangleRec(replayBox, CTP_SURFACE0);
      DrawTextEx(fontTtf, TextFormat("%s", Prompt.text),
                 (Vector2){ Prompt.x, Prompt.y }, Prompt.fsize, 0,
                 Prompt.color);

      DrawTextEx(fontTtf, Attempts.text, (Vector2){ Attempts.x, Attempts.y },
                 Attempts.fsize, 0, Attempts.color);

      DrawTextEx(fontTtf, AttemptsLow.text,
                 (Vector2){ AttemptsLow.x, AttemptsLow.y }, Attempts.fsize, 0,
                 AttemptsLow.color);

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
