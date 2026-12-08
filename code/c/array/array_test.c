#include "array.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      fprintf(stderr, "%s:%d: check failed: %s\n", __FILE__, __LINE__,           \
              #condition);                                                     \
      return EXIT_FAILURE;                                                     \
    }                                                                          \
  } while (0)

static int unallocated(void) {
  const Numbers vector = {0};
  CHECK(size(&vector) == 0);
  CHECK(capacity(&vector) == 0);
  CHECK(is_empty(&vector));
  return EXIT_SUCCESS;
}

static int reserved(void) {
  int items[4] = {0};
  const Numbers vector = {.items = items, .count = 0, .capacity = 4};
  CHECK(size(&vector) == 0);
  CHECK(capacity(&vector) == 4);
  CHECK(is_empty(&vector));
  return EXIT_SUCCESS;
}

static int populated(void) {
  int items[4] = {10, 20};
  const Numbers vector = {.items = items, .count = 2, .capacity = 4};
  CHECK(size(&vector) == 2);
  CHECK(capacity(&vector) == 4);
  CHECK(!is_empty(&vector));
  return EXIT_SUCCESS;
}

int main(int argc, char **argv) {
  const struct {
    const char *name;
    int (*run)(void);
  } tests[] = {
      {"unallocated", unallocated},
      {"reserved", reserved},
      {"populated", populated},
  };

  if (argc > 2) {
    fprintf(stderr, "Usage: %s [scenario]\n", argv[0]);
    return EXIT_FAILURE;
  }

  for (size_t i = 0; i < sizeof tests / sizeof tests[0]; ++i) {
    if (argc == 2 && strcmp(argv[1], tests[i].name) != 0) {
      continue;
    }

    const int result = tests[i].run();
    if (argc == 2 || result != EXIT_SUCCESS) {
      return result;
    }
  }

  if (argc == 2) {
    fprintf(stderr, "Unknown scenario: %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
