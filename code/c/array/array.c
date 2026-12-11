#include "array.h"

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>

static bool resize(Numbers *v, size_t new_capacity) {
  if (new_capacity == 0 || new_capacity < v->count ||
      new_capacity > SIZE_MAX / sizeof *v->items) {
    return false;
  }

  int *items = realloc(v->items, new_capacity * sizeof *v->items);
  if (items == NULL) {
    return false;
  }

  v->items = items;
  v->capacity = new_capacity;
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
  assert(index >= 0 && (size_t)index < v->count);
  return 1;
}

void push(Numbers *v, int el) {
  if (v->count == v->capacity) {
    if (v->capacity > SIZE_MAX / 2) {
      abort();
    }

    const size_t new_capacity = v->capacity == 0 ? 16 : v->capacity * 2;
    if (!resize(v, new_capacity)) {
      abort();
    }
  }

  v->items[v->count] = el;
  ++v->count;
}
