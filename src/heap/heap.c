#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct MaxHeap {
  size_t capacity;
  size_t size;
  int *nodes;
} MaxHeap;

// xor swapping because why not; useless but i like it
void swap(int *a, int *b)
{
  if (*a != *b) {
    *a = *a ^ *b;
    *b = *a ^ *b;
    *a = *a ^ *b;
  }
}

static inline size_t parent_idx(size_t idx)
{
  return (size_t)((idx - 1) / 2);
}

static inline size_t child_l_idx(size_t idx)
{
  return 2 * idx + 1;
}

static inline size_t child_r_idx(size_t idx)
{
  return 2 * idx + 2;
}

MaxHeap init_heap(size_t n)
{
  int *arr = malloc(n * sizeof(int));
  MaxHeap h;
  h.capacity = n;
  h.size = 0;
  h.nodes = arr;
  return h;
}

void bubble_up(MaxHeap *h, size_t idx)
{
  if (idx == 0)
    return;
  size_t p = parent_idx(idx);
  if (h->nodes[p] < h->nodes[idx]) {
    swap(&h->nodes[p], &h->nodes[idx]);
    bubble_up(h, parent_idx(idx));
  }
}

void insert(MaxHeap *h, int value)
{
  if (h->size >= h->capacity) {
    printf("Heap is full!\n");
    exit(EXIT_FAILURE);
  }
  h->nodes[h->size] = value;
  bubble_up(h, h->size);
  h->size++;
}

void sift_down(MaxHeap *h, size_t idx)
{
  size_t ch_l = child_l_idx(idx);
  size_t ch_r = child_r_idx(idx);
  if (ch_l >= h->size)
    return;

  size_t p = ch_l;

  if (ch_r < h->size && h->nodes[ch_r] > h->nodes[ch_l])
    p = ch_r;

  if (h->nodes[idx] < h->nodes[p]) {
    swap(&h->nodes[p], &h->nodes[idx]);
    sift_down(h, p);
  }
}

int pop_max(MaxHeap *h)
{
  if (h->size == 0) {
    printf("Heap is empty!\n");
    exit(EXIT_FAILURE);
  }

  int t = h->nodes[0];
  swap(&h->nodes[0], &h->nodes[h->size - 1]);
  h->size--;
  sift_down(h, 0);
  return t;
}

// main function does heap sort, descending order
int main()
{
  MaxHeap my_heap = init_heap(100);
  insert(&my_heap, 9);
  insert(&my_heap, 18);
  insert(&my_heap, 17);
  insert(&my_heap, 19);
  insert(&my_heap, 43);
  insert(&my_heap, 67);
  insert(&my_heap, 0);
  insert(&my_heap, 1249);
  size_t h = my_heap.size;
  printf("current heap size: %zu\n", my_heap.size);
  for (size_t i = 0; i < h; i++) {
    printf("%d ", pop_max(&my_heap));
  }
  printf("\n");
}
