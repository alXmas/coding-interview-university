#include "array.h"
#include "test_help.h"

#include <stdlib.h>
#include <string.h>

static int test_empty(void) {
  const Numbers empty = {0};
  CHECK(numbers_is_empty(&empty));

  int items[4] = {10, 20};
  Numbers vector = {.items = items, .capacity = 4};
  CHECK(numbers_is_empty(&vector));

  vector.count = 2;
  CHECK(!numbers_is_empty(&vector));
  return EXIT_SUCCESS;
}

static int test_size(void) {
  const Numbers empty = {0};
  CHECK(numbers_size(&empty) == 0);

  int items[4] = {10, 20};
  Numbers vector = {.items = items, .capacity = 4};
  CHECK(numbers_size(&vector) == 0);

  vector.count = 2;
  CHECK(numbers_size(&vector) == 2);
  return EXIT_SUCCESS;
}

static int test_capacity(void) {
  const Numbers empty = {0};
  CHECK(numbers_capacity(&empty) == 0);

  int items[4] = {10, 20};
  Numbers vector = {.items = items, .capacity = 4};
  CHECK(numbers_capacity(&vector) == 4);

  vector.count = 2;
  CHECK(numbers_capacity(&vector) == 4);
  return EXIT_SUCCESS;
}

static int test_at(void) {
  int items[4] = {10, 20};
  const Numbers vector = {.items = items, .count = 2, .capacity = 4};
  CHECK(numbers_at(&vector, 0) == 10);
  CHECK(numbers_at(&vector, 1) == 20);
  return EXIT_SUCCESS;
}

static int test_push(void) {
  Numbers vector = {0};
  numbers_push(&vector, 1);
  CHECK(numbers_size(&vector) == 1);
  CHECK(numbers_capacity(&vector) == 16);
  CHECK(!numbers_is_empty(&vector));
  CHECK(vector.items[0] == 1);

  for (int item = 2; item <= 16; ++item) {
    numbers_push(&vector, item);
  }
  CHECK(numbers_size(&vector) == 16);
  CHECK(numbers_capacity(&vector) == 16);

  numbers_push(&vector, 17);
  CHECK(numbers_size(&vector) == 17);
  CHECK(numbers_capacity(&vector) == 32);
  for (size_t index = 0; index < 17; ++index) {
    CHECK(vector.items[index] == (int)index + 1);
  }

  numbers_free(&vector);
  CHECK(numbers_is_empty(&vector));
  CHECK(numbers_capacity(&vector) == 0);
  CHECK(vector.items == NULL);
  return EXIT_SUCCESS;
}

static int test_insert(void) {
  int items[5] = {0, 1, 2, 3, 4};
  int expected_items[5] = {4, 1, 2, 3, 4};
  Numbers vector = {.items = items, .count = 5, .capacity = 10};

  numbers_insert(&vector, 0, 4);

  CHECK(numbers_size(&vector) == 5);
  CHECK(numbers_at(&vector, 0) == 4);
  CHECK(0 == memcmp(vector.items, expected_items, sizeof(expected_items)));

  return EXIT_SUCCESS;
}

static int test_prepend(void) {
  int items[5] = {0, 1, 2, 3, 4};
  int expected_items[6] = {7, 0, 1, 2, 3, 4};
  Numbers vector = {.items = items, .count = 5, .capacity = 10};

  numbers_prepend(&vector, 7);

  CHECK(numbers_size(&vector) == 6);
  CHECK(numbers_at(&vector, 0) == 7);
  CHECK(0 == memcmp(vector.items, expected_items, sizeof(expected_items)));

  return EXIT_SUCCESS;
}

static int test_pop(void) {
  int items[5] = {0, 1, 2, 3, 4};
  int expected_items[4] = {0, 1, 2, 3};
  Numbers vector = {.items = items, .count = 5, .capacity = 10};

  CHECK(numbers_pop(&vector) == 4);
  CHECK(numbers_size(&vector) == 4);
  CHECK(0 == memcmp(vector.items, expected_items, sizeof(expected_items)));

  return EXIT_SUCCESS;
}

static int test_find(void) {
  int items[5] = {0, 1, 2, 3, 4};
  Numbers vector = {.items = items, .count = 5, .capacity = 10};

  CHECK(numbers_find(&vector, 100) == -1);
  CHECK(numbers_find(&vector, 3) == 3);

  return EXIT_SUCCESS;
}

static int test_delete(void) {
  int items[5] = {0, 3, 3, 3, 4};
  int expected_items[4] = {0, 3, 3, 4};
  Numbers vector = {.items = items, .count = 5, .capacity = 10};

  numbers_delete(&vector, 3);

  CHECK(numbers_size(&vector) == 4);
  CHECK(0 == memcmp(vector.items, expected_items, sizeof(expected_items)));

  return EXIT_SUCCESS;
}

int main(void) {
  int failures = 0;
  failures += test_empty() != EXIT_SUCCESS;
  failures += test_size() != EXIT_SUCCESS;
  failures += test_capacity() != EXIT_SUCCESS;
  failures += test_at() != EXIT_SUCCESS;
  failures += test_push() != EXIT_SUCCESS;
  failures += test_insert() != EXIT_SUCCESS;
  failures += test_prepend() != EXIT_SUCCESS;
  failures += test_pop() != EXIT_SUCCESS;
  failures += test_find() != EXIT_SUCCESS;
  failures += test_delete() != EXIT_SUCCESS;

  return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
