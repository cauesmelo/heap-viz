typedef struct {
  int *data;    // array of elements
  int size;     // current number of elements
  int capacity; // max elements before resize
} MinHeap;

MinHeap CreateMinHeap(int capacity);

void AddToMinHeap(MinHeap *h, int n);