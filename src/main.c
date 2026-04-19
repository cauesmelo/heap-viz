#include "min_heap.h"
#include "raylib.h"
#include <stdio.h>

int main() {
  InitWindow(800, 600, "Min-Heap Viz");
  SetTargetFPS(60);

  MinHeap h = CreateMinHeap(10);

  AddToMinHeap(&h, 2);
  AddToMinHeap(&h, 3);
  AddToMinHeap(&h, 4);

  while (!WindowShouldClose()) {
    BeginDrawing();

    ClearBackground(RAYWHITE);

    for (int i = 0; i < h.size; i++) {
      char text[16];
      sprintf(text, "%d", h.data[i]);
      DrawText(text, 100 + i * 50, 200, 40, LIGHTGRAY);
    }

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
