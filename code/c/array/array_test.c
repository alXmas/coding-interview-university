#include "array.h"
#include "test_help.h"

#include <stdlib.h>

static int test_empty(void) {
  const Numbers empty = {0};
  CHECK(is_empty(&empty));

  int items[4] = {10, 20};
  Numbers vector = {.items = items, .capacity = 4};
  CHECK(is_empty(&vector));

  vector.count = 2;
  CHECK(!is_empty(&vector));
  return EXIT_SUCCESS;
}

static int test_size(void) {
  const Numbers empty = {0};
  CHECK(size(&empty) == 0);

  int items[4] = {10, 20};
  Numbers vector = {.items = items, .capacity = 4};
  CHECK(size(&vector) == 0);

  vector.count = 2;
  CHECK(size(&vector) == 2);
  return EXIT_SUCCESS;
}

static int test_capacity(void) {
  const Numbers empty = {0};
  CHECK(capacity(&empty) == 0);

  int items[4] = {10, 20};
  Numbers vector = {.items = items, .capacity = 4};
  CHECK(capacity(&vector) == 4);

  vector.count = 2;
  CHECK(capacity(&vector) == 4);
  return EXIT_SUCCESS;
}

static int test_at(void) {
  const Numbers empty = {0};
  CHECK_ERROR(at(&empty, 0));

  int items[4] = {10, 20};
  const Numbers reserved = {.items = items, .capacity = 4};
  CHECK_ERROR(at(&reserved, 0));

  const Numbers vector = {.items = items, .count = 2, .capacity = 4};
  CHECK_ERROR(at(&vector, -1));
  CHECK_ERROR(at(&vector, 2));
  CHECK(at(&vector, 0) == 10);
  CHECK(at(&vector, 1) == 20);
  return EXIT_SUCCESS;
}

static int test_push(void) {
  Numbers vector = {0};
  push(&vector, 1);
  CHECK(size(&vector) == 1);
  CHECK(capacity(&vector) == 16);
  CHECK(!is_empty(&vector));
  CHECK(vector.items[0] == 1);

  for (int item = 2; item <= 16; ++item) {
    push(&vector, item);
  }
  CHECK(size(&vector) == 16);
  CHECK(capacity(&vector) == 16);

  push(&vector, 17);
  CHECK(size(&vector) == 17);
  CHECK(capacity(&vector) == 32);
  for (int index = 0; index < 17; ++index) {
    CHECK(vector.items[index] == index + 1);
  }

  free(vector.items);
  return EXIT_SUCCESS;
}

int main(void) {
  int failures = 0;
  failures += test_empty() != EXIT_SUCCESS;
  failures += test_size() != EXIT_SUCCESS;
  failures += test_capacity() != EXIT_SUCCESS;
  failures += test_at() != EXIT_SUCCESS;
  failures += test_push() != EXIT_SUCCESS;
  return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
