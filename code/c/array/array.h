#ifndef ARRAY_H
#define ARRAY_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
  int *items;
  size_t count;
  size_t capacity;
} Numbers;

void numbers_free(Numbers *v);

size_t numbers_size(const Numbers *v);
size_t numbers_capacity(const Numbers *v);
bool numbers_is_empty(const Numbers *v);
int numbers_at(const Numbers *v, size_t index);

void numbers_push(Numbers *v, int item);
void numbers_insert(Numbers *v, size_t index, int item);
void numbers_prepend(Numbers *v, int item);
void numbers_pop(Numbers *v);
void numbers_delete(Numbers *v, size_t index);
void numbers_remove(Numbers *v, int item);
ptrdiff_t numbers_find(const Numbers *v, int item);

#endif
