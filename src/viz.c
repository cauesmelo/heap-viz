#include "viz.h"

#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>

// --- layout constants ----------------------------------------------------

#define NODE_RADIUS 26
#define LEVEL_HEIGHT 90
#define TREE_TOP_Y 110
#define ARRAY_CELL 44
#define ARRAY_BOTTOM_OFFSET 90

#define NODE_FONT 22
#define ARRAY_FONT 18
#define INDEX_FONT 12
#define HUD_FONT 16
#define INPUT_FONT 20

static const float HIGHLIGHT_DURATION = 0.7f;

// --- visual state (file-local) -------------------------------------------

// Most-recently touched index, fades over HIGHLIGHT_DURATION seconds.
static int highlight_idx = -1;
static float highlight_timer = 0.0f;

// Buffer for the number the user is currently typing.
static char input_buf[8] = {0};
static int input_len = 0;

static void flash(int idx) {
  highlight_idx = idx;
  highlight_timer = HIGHLIGHT_DURATION;
}

static bool is_highlighted(int idx) {
  return idx == highlight_idx && highlight_timer > 0;
}

static void load_demo(MinHeap *h) {
  static const int demo[] = {7, 2, 9, 1, 5, 8, 3, 6, 4};
  min_heap_clear(h);
  for (size_t i = 0; i < sizeof(demo) / sizeof(demo[0]); i++) {
    min_heap_add(h, demo[i]);
  }
  highlight_idx = -1;
}

// --- input ---------------------------------------------------------------

static void consume_typed_digits(void) {
  int c = GetCharPressed();
  while (c > 0) {
    if (c >= '0' && c <= '9' && input_len < (int)sizeof(input_buf) - 1) {
      input_buf[input_len++] = (char)c;
      input_buf[input_len] = '\0';
    }
    c = GetCharPressed();
  }
  if (IsKeyPressed(KEY_BACKSPACE) && input_len > 0) {
    input_buf[--input_len] = '\0';
  }
}

static void handle_commands(MinHeap *h) {
  if (IsKeyPressed(KEY_ENTER) && input_len > 0) {
    int value = atoi(input_buf);
    if (min_heap_add(h, value)) {
      flash(h->size - 1);
    }
    input_buf[0] = '\0';
    input_len = 0;
    return;
  }

  // Letter commands fire only when the user isn't mid-typing,
  // so a future "type 'p' for some reason" never collides with pop.
  if (input_len > 0) {
    return;
  }

  if (IsKeyPressed(KEY_P) && !min_heap_is_empty(h)) {
    min_heap_pop(h);
    flash(0); // newly-promoted root after sift-down
  } else if (IsKeyPressed(KEY_C)) {
    min_heap_clear(h);
    highlight_idx = -1;
  } else if (IsKeyPressed(KEY_R)) {
    load_demo(h);
  }
}

// --- drawing -------------------------------------------------------------

static void draw_centered_text(const char *text, int cx, int cy, int font,
                               Color c) {
  int w = MeasureText(text, font);
  DrawText(text, cx - w / 2, cy - font / 2, font, c);
}

static void draw_node(int idx, float x, float y, int value) {
  bool hot = is_highlighted(idx);
  Color fill = hot ? GOLD : SKYBLUE;
  Color border = hot ? ORANGE : DARKBLUE;

  DrawCircle((int)x, (int)y, NODE_RADIUS, fill);
  // Drawn twice for a slightly thicker border without needing a ring shape.
  DrawCircleLines((int)x, (int)y, NODE_RADIUS, border);
  DrawCircleLines((int)x, (int)y, NODE_RADIUS - 1, border);

  char text[16];
  snprintf(text, sizeof(text), "%d", value);
  draw_centered_text(text, (int)x, (int)y, NODE_FONT, BLACK);
}

// Recursively render the binary tree. dx is the horizontal distance to each
// child; it halves at every level so leaves don't overlap.
//
// Drawing order matters: lines first, then children (which draw their own
// lines and nodes), then *this* node on top so circles cleanly cap the lines.
static void draw_subtree(const MinHeap *h, int i, float x, float y, float dx) {
  if (i >= h->size) {
    return;
  }
  int left = 2 * i + 1;
  int right = 2 * i + 2;
  float child_y = y + LEVEL_HEIGHT;

  if (left < h->size) {
    DrawLineEx((Vector2){x, y}, (Vector2){x - dx, child_y}, 2, GRAY);
  }
  if (right < h->size) {
    DrawLineEx((Vector2){x, y}, (Vector2){x + dx, child_y}, 2, GRAY);
  }

  draw_subtree(h, left, x - dx, child_y, dx / 2);
  draw_subtree(h, right, x + dx, child_y, dx / 2);

  draw_node(i, x, y, h->data[i]);
}

static void draw_array(const MinHeap *h) {
  int total_w = h->size * ARRAY_CELL;
  int x0 = VIZ_SCREEN_W / 2 - total_w / 2;
  int y = VIZ_SCREEN_H - ARRAY_BOTTOM_OFFSET;

  DrawText("Array (heap stored as a flat buffer):", 20, y - 26, HUD_FONT,
           DARKGRAY);

  for (int i = 0; i < h->size; i++) {
    int x = x0 + i * ARRAY_CELL;
    bool hot = is_highlighted(i);

    DrawRectangle(x, y, ARRAY_CELL, ARRAY_CELL, hot ? GOLD : LIGHTGRAY);
    DrawRectangleLines(x, y, ARRAY_CELL, ARRAY_CELL, DARKGRAY);

    char text[16];
    snprintf(text, sizeof(text), "%d", h->data[i]);
    draw_centered_text(text, x + ARRAY_CELL / 2, y + ARRAY_CELL / 2, ARRAY_FONT,
                       BLACK);

    char idx[8];
    snprintf(idx, sizeof(idx), "%d", i);
    draw_centered_text(idx, x + ARRAY_CELL / 2, y + ARRAY_CELL + INDEX_FONT,
                       INDEX_FONT, GRAY);
  }
}

static void draw_hud(const MinHeap *h) {
  DrawText("Type a number, ENTER to add  |  P pop min  |  C clear  |  R demo  "
           "|  ESC quit",
           20, 20, HUD_FONT, DARKGRAY);

  char status[64];
  snprintf(status, sizeof(status), "size=%d  capacity=%d", h->size,
           h->capacity);
  int sw = MeasureText(status, HUD_FONT);
  DrawText(status, VIZ_SCREEN_W - sw - 20, 20, HUD_FONT, DARKGRAY);

  char prompt[32];
  snprintf(prompt, sizeof(prompt), "input: %s_", input_buf);
  DrawText(prompt, 20, 48, INPUT_FONT, MAROON);

  if (!min_heap_is_empty(h)) {
    char min_str[32];
    snprintf(min_str, sizeof(min_str), "min = %d", min_heap_peek(h));
    DrawText(min_str, 20, 76, ARRAY_FONT, DARKGREEN);
  }
}

// --- public entry points -------------------------------------------------

void viz_update(MinHeap *h, float dt) {
  if (highlight_timer > 0) {
    highlight_timer -= dt;
    if (highlight_timer <= 0) {
      highlight_idx = -1;
    }
  }
  consume_typed_digits();
  handle_commands(h);
}

void viz_draw(const MinHeap *h) {
  draw_hud(h);
  draw_subtree(h, 0, VIZ_SCREEN_W / 2.0f, TREE_TOP_Y, VIZ_SCREEN_W / 4.0f);
  draw_array(h);
}
