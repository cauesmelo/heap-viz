#pragma once

#include "min_heap.h"

// Canonical window dimensions. Exposed so main.c can size the raylib window.
#define VIZ_SCREEN_W 1100
#define VIZ_SCREEN_H 720

// Per-frame state advance: handles keyboard input (which may mutate `h`)
// and ticks visual timers forward by `dt` seconds.
void viz_update(MinHeap *h, float dt);

// Render the current frame. Must be called between BeginDrawing/EndDrawing.
void viz_draw(const MinHeap *h);
