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

void numbers_free(Numbers *v) {
  if (v == NULL) {
    return;
  }
  free(v->items);
  v->items = NULL;
  v->count = 0;
  v->capacity = 0;
}

size_t numbers_size(const Numbers *v) {
  assert(v != NULL);
  return v->count;
}

size_t numbers_capacity(const Numbers *v) {
  assert(v != NULL);
  return v->capacity;
}

bool numbers_is_empty(const Numbers *v) {
  assert(v != NULL);
  return v->count == 0;
}

int numbers_at(const Numbers *v, size_t index) {
  assert(v != NULL);
  assert(index < v->count);

  return v->items[index];
}

void numbers_push(Numbers *v, int item) {
  assert(v != NULL);
  if (v->count == v->capacity) {
    if (v->capacity > SIZE_MAX / 2) {
      abort();
    }

    const size_t new_capacity = v->capacity == 0 ? 16 : v->capacity * 2;
    if (!resize(v, new_capacity)) {
      abort();
    }
  }

  v->items[v->count] = item;
  ++v->count;
}

void numbers_insert(Numbers *v, size_t index, int item) {
  assert(v != NULL);
  v->items[index] = item;
}

void numbers_prepend(Numbers *v, int item) {
  assert(v != NULL);

  int result_items[v->count + 1];
  for (size_t i = 0; i < v->count; i++) {
    result_items[i + 1] = v->items[i];
  }
  result_items[0] = item;
  v->items = result_items;
  v->count += 1;
}

int numbers_pop(Numbers *v) {
  int result_items = (int *)malloc(sizeof(int) * (v->count - 1));
  int result = v->items[v->count - 1];

  for (size_t i = 0; i < v->count - 1; i++) {
    result_items[i] = v->items[i];
  }

  v->items = result_items;
  v->count -= 1;
  free

      return result;
}

int numbers_find(Numbers *v, int item) {
  for (size_t i = 0; i < v->count; i++) {
    if (v->items[i] == item) {
      return (int)i;
    }
  }
  return -1;
}

void numbers_delete(Numbers *v, size_t index) {
  int result_items[v->count - 1];

  v->items = result_items;
}
