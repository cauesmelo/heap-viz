#pragma once

#include <stdbool.h>

// A minimum binary heap of ints, stored as a flat array (the standard
// "implicit binary tree" representation: parent of i is (i-1)/2, children
// of i are 2i+1 and 2i+2).
//
// The struct is intentionally transparent so callers can render it without
// going through accessors. Only the API below is allowed to *mutate* the
// fields; treat them as read-only outside this module.
typedef struct {
  int *data;    // owned buffer of `capacity` ints; NULL if capacity == 0
  int  size;    // current number of elements (0 <= size <= capacity)
  int  capacity;
} MinHeap;

// --- Lifecycle -----------------------------------------------------------

// Allocate a heap with room for `capacity` ints (capacity may be 0).
// On allocation failure, returns a valid empty heap (data=NULL, capacity=0).
MinHeap min_heap_create(int capacity);

// Free internal storage. Safe to call multiple times. After the call the
// heap is left in a valid empty state (so further operations don't crash).
void min_heap_destroy(MinHeap *h);

// Reset to size 0 without releasing memory.
void min_heap_clear(MinHeap *h);

// --- Inspection ----------------------------------------------------------

bool min_heap_is_empty(const MinHeap *h);

// Return the smallest element. Precondition: !min_heap_is_empty(h).
// Violating the precondition is undefined behavior in release builds and
// trips an assert in debug builds.
int  min_heap_peek(const MinHeap *h);

// --- Modification --------------------------------------------------------

// Insert `n`. Returns false only if the underlying realloc failed.
// On false return the heap is unchanged.
bool min_heap_add(MinHeap *h, int n);

// Remove and return the smallest element. Same precondition as peek.
int  min_heap_pop(MinHeap *h);

// --- Bulk construction ---------------------------------------------------

// Build a heap from an existing array using Floyd's O(n) heapify.
// Negative `n` is treated as 0. On allocation failure returns an empty heap.
MinHeap min_heap_from_array(const int *arr, int n);
