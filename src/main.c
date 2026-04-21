#include "min_heap.h"
#include "raylib.h"
#include "viz.h"

int main(void) {
  InitWindow(VIZ_SCREEN_W, VIZ_SCREEN_H, "Min-Heap Viz");
  SetTargetFPS(60);

  // Seed with a small dataset using the O(n) bulk-build path.
  static const int seed[] = {7, 2, 9, 1, 5, 8, 3, 6, 4};
  MinHeap          h      = min_heap_from_array(seed, sizeof(seed) / sizeof(seed[0]));

  while (!WindowShouldClose()) {
    viz_update(&h, GetFrameTime());

    BeginDrawing();
    ClearBackground(RAYWHITE);
    viz_draw(&h);
    EndDrawing();
  }

  min_heap_destroy(&h);
  CloseWindow();
  return 0;
}
