#include "array.h"
#include "test_help.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int unallocated(void) {
  const Numbers vector = {0};
  CHECK(size(&vector) == 0);
  CHECK(capacity(&vector) == 0);
  CHECK(is_empty(&vector));
  CHECK_ERROR(at(&vector, 0));
  return EXIT_SUCCESS;
}

static int reserved(void) {
  int items[4] = {0};
  const Numbers vector = {.items = items, .count = 0, .capacity = 4};
  CHECK(size(&vector) == 0);
  CHECK(capacity(&vector) == 4);
  CHECK(is_empty(&vector));
  CHECK_ERROR(at(&vector, 0));
  return EXIT_SUCCESS;
}

static int populated(void) {
  int items[4] = {10, 20};
  const Numbers vector = {.items = items, .count = 2, .capacity = 4};
  CHECK(size(&vector) == 2);
  CHECK(capacity(&vector) == 4);
  CHECK(!is_empty(&vector));
  CHECK(at(&vector, 1) == 20);
  return EXIT_SUCCESS;
}

static int test_at(void) {
  int items[4] = {10, 20};
  const Numbers vector = {.items = items, .count = 2, .capacity = 4};
  CHECK(at(&vector, 0) == 10);
  CHECK(at(&vector, 1) == 20);
  CHECK_ERROR(at(&vector, -1));
  CHECK_ERROR(at(&vector, 2));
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
      {"at", test_at},
  };

  if (argc > 2) {
    fprintf(stderr, "Usage: %s [scenario[:line]]\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *scenario = argc == 2 ? argv[1] : NULL;
  char *separator = scenario ? strchr(scenario, ':') : NULL;
  if (separator) {
    *separator = '\0';
    const char *line_text = separator + 1;
    char *end;
    errno = 0;
    test_check_line = strtol(line_text, &end, 10);
    if (*line_text < '0' || *line_text > '9' ||
        *end != '\0' || errno == ERANGE || test_check_line < 1) {
      fprintf(stderr, "Invalid check line: %s\n", line_text);
      return EXIT_FAILURE;
    }
  }

  for (size_t i = 0; i < sizeof tests / sizeof tests[0]; ++i) {
    if (scenario && strcmp(scenario, tests[i].name) != 0) {
      continue;
    }

    const int result = tests[i].run();
    if (test_check_line != 0 && !test_check_found) {
      fprintf(stderr, "No check at array_test.c:%ld in scenario %s\n",
              test_check_line, tests[i].name);
      return EXIT_FAILURE;
    }
    if (scenario || result != EXIT_SUCCESS) {
      return result;
    }
  }

  if (scenario) {
    fprintf(stderr, "Unknown scenario: %s\n", scenario);
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
