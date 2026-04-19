#include "min_heap.h"
#include <stdlib.h>

MinHeap CreateMinHeap(int capacity) {
  MinHeap h;
  h.capacity = capacity;
  h.size = 0;
  h.data = malloc(sizeof(int) * capacity);

  return h;
}

void AddToMinHeap(MinHeap *h, int n) {
  if (h->size >= h->capacity) {
    h->capacity *= 2;
    h->data = realloc(h->data, sizeof(int) * h->capacity);
  }

  h->data[h->size] = n;
  h->size++;
}