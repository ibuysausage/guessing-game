// TODO: make text align not be restricted to Prompt.width & Prompt.x like if
// needed another text not prompt. thats why its TExt struct not prompt struct

#include "functions.h"
#include "raylib.h"
#include <iso646.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_LETTER_COUNT 3

void reset(int screenWidth, unsigned short int *num);
void draw(void);

unsigned short int guess = 0;
unsigned int attemps = 0;
unsigned int attemptLow = UINT_MAX;
unsigned int letterCount = 0;
int screenWidth = 500;
int screenHeight = 500;
char input[MAX_LETTER_COUNT + 1] = "\0";
bool mouseOnText = false;
bool win = false;
Rectangle inputBox;
Rectangle replayBox;
struct Text Prompt;
struct Text Replay;

int main(void)
{
  unsigned short int num = randNum(1, 100);
  char *endptr;

  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  SetTargetFPS(60);

  InitWindow(screenWidth, screenHeight, "GuessingGame");
  SetWindowMinSize(screenWidth, screenHeight);

  Prompt.promptText = "Guess!";
  Prompt.promptColor = MAGENTA;
  Prompt.fsize = 45;
  Prompt.width = MeasureText(Prompt.promptText, Prompt.fsize);
  Prompt.x = screenWidth / 2 - Prompt.width / 2;
  Prompt.y = 100;

  Replay.promptText = "Replay?";
  Replay.promptColor = DARKGRAY;
  Replay.fsize = 45;
  Replay.width = MeasureText(Replay.promptText, Replay.fsize);
  Replay.x = screenWidth / 2 - Replay.width / 2;
  Replay.y = 370;

  while(!WindowShouldClose())
    {
      screenWidth = GetScreenWidth();
      screenHeight = GetScreenHeight();

      int key = GetCharPressed();

      while(key > 0)
        {
          if(letterCount < MAX_LETTER_COUNT)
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
              Prompt.promptText = "Too High!";
              Prompt.promptColor = RED;
              attemps++;
            }
          else if(guess < num && guess != 0)
            {
              Prompt.promptText = "Too Low!";
              Prompt.promptColor = YELLOW;
              attemps++;
            }
          else if(guess == num)
            {
              Prompt.promptText = "You Win!";
              Prompt.promptColor = GREEN;
              win = true;
              attemps++;

              if(attemps < attemptLow)
                attemptLow = attemps;
            }
          else
            {
              Prompt.promptText = "Guess!";
              Prompt.promptColor = MAGENTA;
            }

          textAlign(Prompt.promptText, &Prompt);

          input[0] = '\0';
          letterCount = 0;
        }

      // x & width are NOT changed if window is resized
      // Only if ENTER is pressed
      textAlign(Prompt.promptText, &Prompt);

      // 2/4 of screen or smth.
      inputBox = (Rectangle){ screenWidth / 2.0f - screenWidth / 4.0f, 370,
                              screenWidth * 2.0f / 4.0f, 50 };

      textAlign(Replay.promptText, &Replay);
      replayBox = (Rectangle){ Replay.x - 20, 370, Replay.width + 40, 50 };

      if(CheckCollisionPointRec(GetMousePosition(), inputBox))
        mouseOnText = true;
      else
        mouseOnText = false;

      if(mouseOnText == true && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        reset(screenWidth, &num);

      draw();
    }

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
  Prompt.promptText = "Guess!";
  Prompt.fsize = 45;
  Prompt.width = MeasureText(Prompt.promptText, Prompt.fsize);
  Prompt.x = screenWidth / 2 - Prompt.width / 2;
  Prompt.y = 100;
  Prompt.promptColor = MAGENTA;
}

void draw(void)
{
  // TODO: optimize this
  const char *attemptText = TextFormat("Attempts: %d", attemps);
  const char *attemptHigh = TextFormat("Low-Score: %u", attemptLow);
  int attemptHighWidth = MeasureText(attemptHigh, Prompt.fsize);
  int attemptWidth = MeasureText(attemptText, Prompt.fsize);
  int attemptHighX = screenWidth / 2 - attemptHighWidth / 2;
  int attemptX = screenWidth / 2 - attemptWidth / 2;

  BeginDrawing();

  ClearBackground(BLACK);
  if(!win)
    DrawRectangleRec(inputBox, LIGHTGRAY);

  DrawText(input, inputBox.x + 5, inputBox.y + 5, Prompt.fsize, MAGENTA);

  DrawText(TextFormat("%s", Prompt.promptText), Prompt.x, Prompt.y,
           Prompt.fsize, Prompt.promptColor);

  if(win)
    {
      DrawRectangleRec(replayBox, LIGHTGRAY);
      DrawText(TextFormat("%s", Prompt.promptText), Prompt.x, Prompt.y,
               Prompt.fsize, Prompt.promptColor);

      DrawText(attemptText, attemptX, Prompt.y + 50, Prompt.fsize, WHITE);
      DrawText(attemptHigh, attemptHighX, Prompt.y + 100, Prompt.fsize, WHITE);

      textAlign("Replay?", &Replay);
      if(mouseOnText == true)
        DrawText("Replay?", Replay.x, inputBox.y, Prompt.fsize, GOLD);
      else
        DrawText("Replay?", Replay.x, inputBox.y, Prompt.fsize, DARKGRAY);
      ;
    }

  EndDrawing();
}
