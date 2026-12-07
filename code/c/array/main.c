#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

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
void delete(Numbers *v, int index);
void rem(Numbers *v, int item);
int find(Numbers *v, int item);
void push(Numbers *v, int el);

static bool resize(Numbers *v, int new_capacity);

int main(void) {
  Numbers x = {.items = malloc(sizeof(int) * 2), .count = 0, .capacity = 2};

  for (int i = 0; i < 10; i++) {
    if (x.count == x.capacity) {
      bool res_result = resize(&x, x.capacity * 2);
      if (res_result == false) {
        printf("Cant resize numbers");
      }
    }
    x.items[x.count] = i;
    x.count++;
  }

  for (int i = 0; i < 10; i++) {
    printf("%d", x.items[i]);
  };
}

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

