#include "raylib.h"
#include <stdio.h>

int main() {
  InitWindow(800, 600, "Min-Heap Viz");
  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    BeginDrawing();

    ClearBackground(RAYWHITE);
    DrawText("Hello World!", 190, 200, 40, LIGHTGRAY);

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
