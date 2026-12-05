#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int *items;
  size_t count;
  size_t capacity;
} Numbers;

int main(void) {
  Numbers x = {.items = malloc(sizeof(int) * 2), .count = 0, .capacity = 2};

  for (int i = 0; i < 10; i++) {
    if (x.count == x.capacity) {
      int *rel = realloc(x.items, sizeof(int) * x.capacity * 2);
      if (rel == NULL) {
        printf(stderr, "Не хватает памяти\n");
      }
    }
    x.items[x.count] = i;
    x.count++;
  }

  for (int i = 0; i < 10; i++) {
    printf("%d", x.items[i]);
  };
}
