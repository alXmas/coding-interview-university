#ifndef ARRAY_H
#define ARRAY_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
  int *items;
  size_t count;
  size_t capacity;
} Numbers;

size_t size(const Numbers *v);
size_t capacity(const Numbers *v);
bool is_empty(const Numbers *v);
int at(const Numbers *v, int index);

void insert(Numbers *v, int index, int item);
void prepend(Numbers *v, int item);
void pop(Numbers *v);
//void delete(Numbers *v, int index);
void rem(Numbers *v, int item);
int find(Numbers *v, int item);
void push(Numbers *v, int el);

#endif
