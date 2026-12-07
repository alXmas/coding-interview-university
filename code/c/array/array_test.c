#include "array.h"

#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      fprintf(stderr, "%s:%d: check failed: %s\n", __FILE__, __LINE__,           \
              #condition);                                                     \
      return EXIT_FAILURE;                                                     \
    }                                                                          \
  } while (0)

int main(void) {
  const Numbers unallocated = {0};
  CHECK(size(&unallocated) == 0);
  CHECK(capacity(&unallocated) == 0);
  CHECK(is_empty(&unallocated));

  int items[4] = {10, 20};
  const Numbers reserved = {.items = items, .count = 0, .capacity = 4};
  CHECK(size(&reserved) == 0);
  CHECK(capacity(&reserved) == 4);
  CHECK(is_empty(&reserved));

  const Numbers populated = {.items = items, .count = 2, .capacity = 4};
  CHECK(size(&populated) == 2);
  CHECK(capacity(&populated) == 4);
  CHECK(!is_empty(&populated));

  return EXIT_SUCCESS;
}
