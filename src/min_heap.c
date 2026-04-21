#include "min_heap.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

// --- private helpers -----------------------------------------------------

static void swap_int(int *a, int *b) {
  int tmp = *a;
  *a = *b;
  *b = tmp;
}

// Bubble data[i] up while it's smaller than its parent. O(log n).
static void sift_up(MinHeap *h, int i) {
  while (i > 0) {
    int parent = (i - 1) / 2;
    if (h->data[i] >= h->data[parent]) {
      break;
    }
    swap_int(&h->data[i], &h->data[parent]);
    i = parent;
  }
}

// Push data[i] down while it's larger than its smallest child. O(log n).
static void sift_down(MinHeap *h, int i) {
  for (;;) {
    int left     = 2 * i + 1;
    int right    = 2 * i + 2;
    int smallest = i;

    if (left  < h->size && h->data[left]  < h->data[smallest]) smallest = left;
    if (right < h->size && h->data[right] < h->data[smallest]) smallest = right;
    if (smallest == i) {
      break;
    }
    swap_int(&h->data[i], &h->data[smallest]);
    i = smallest;
  }
}

// Make sure there's room for at least one more element.
// Returns false iff realloc failed (in which case the heap is unchanged).
static bool ensure_room_for_one_more(MinHeap *h) {
  if (h->size < h->capacity) {
    return true;
  }
  int  new_capacity = h->capacity > 0 ? h->capacity * 2 : 1;
  int *new_data     = realloc(h->data, sizeof(int) * (size_t)new_capacity);
  if (!new_data) {
    return false;
  }
  h->data     = new_data;
  h->capacity = new_capacity;
  return true;
}

// --- public API ----------------------------------------------------------

MinHeap min_heap_create(int capacity) {
  if (capacity < 0) {
    capacity = 0;
  }
  MinHeap h = {0};
  if (capacity > 0) {
    h.data     = malloc(sizeof(int) * (size_t)capacity);
    h.capacity = h.data ? capacity : 0; // honest about allocation failure
  }
  return h;
}

void min_heap_destroy(MinHeap *h) {
  free(h->data); // free(NULL) is a no-op, so this is idempotent
  h->data     = NULL;
  h->size     = 0;
  h->capacity = 0;
}

void min_heap_clear(MinHeap *h) {
  h->size = 0;
}

bool min_heap_is_empty(const MinHeap *h) {
  return h->size == 0;
}

int min_heap_peek(const MinHeap *h) {
  assert(h->size > 0 && "min_heap_peek on empty heap");
  return h->data[0];
}

bool min_heap_add(MinHeap *h, int n) {
  if (!ensure_room_for_one_more(h)) {
    return false;
  }
  h->data[h->size++] = n;
  sift_up(h, h->size - 1);
  return true;
}

int min_heap_pop(MinHeap *h) {
  assert(h->size > 0 && "min_heap_pop on empty heap");
  int min = h->data[0];
  h->size--;
  if (h->size > 0) {
    h->data[0] = h->data[h->size];
    sift_down(h, 0);
  }
  return min;
}

MinHeap min_heap_from_array(const int *arr, int n) {
  if (n < 0) {
    n = 0;
  }
  MinHeap h = min_heap_create(n);
  if (h.capacity < n) {
    return h; // OOM; caller gets a valid empty heap
  }

  if (n > 0) {
    memcpy(h.data, arr, (size_t)n * sizeof(int));
  }
  h.size = n;

  // Floyd's O(n) heapify: sift_down every non-leaf node, bottom-up.
  // The last non-leaf is at index (n / 2) - 1.
  for (int i = n / 2 - 1; i >= 0; i--) {
    sift_down(&h, i);
  }
  return h;
}
