#include "array.h"

#include <stdlib.h>

static bool resize(Numbers *v, int new_capacity) {
  int *rel = realloc(v->items, sizeof(int) * new_capacity);
  v->capacity = new_capacity;
  if (rel == NULL) {
    return false;
  }

  return true;
}

size_t size(const Numbers *v) {
  return v->count;
}

size_t capacity(const Numbers *v) {
  return v->capacity;
}

bool is_empty(const Numbers *v) {
  return v -> count == 0;
}

int at(const Numbers *v, int index) {
  if (index < 0 || (size_t)index >= v->count) {
    abort();
  }
  return v->items[index];
}
