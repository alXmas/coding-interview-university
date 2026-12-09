#ifndef TEST_HELP_H
#define TEST_HELP_H

#include <errno.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

static long test_check_line;
static bool test_check_found;

static inline bool test_should_run_check(long line) {
  if (test_check_line == line) {
    test_check_found = true;
    return true;
  }
  return test_check_line == 0;
}

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!test_should_run_check(__LINE__)) {                                     \
      break;                                                                   \
    }                                                                          \
    if (!(condition)) {                                                        \
      fprintf(stderr, "%s:%d: check failed: %s\n", __FILE__, __LINE__,         \
              #condition);                                                     \
      return EXIT_FAILURE;                                                     \
    }                                                                          \
  } while (0)

#define CHECK_ERROR(expression)                                                \
  do {                                                                         \
    if (!test_should_run_check(__LINE__)) {                                     \
      break;                                                                   \
    }                                                                          \
    const pid_t check_error_child = fork();                                    \
    if (check_error_child == 0) {                                              \
      (void)(expression);                                                      \
      _Exit(EXIT_SUCCESS);                                                     \
    }                                                                          \
    if (!wait_for_abort(check_error_child)) {                                  \
      fprintf(stderr, "%s:%d: expected SIGABRT from %s\n", __FILE__, __LINE__, \
              #expression);                                                    \
      return EXIT_FAILURE;                                                     \
    }                                                                          \
  } while (0)

static inline bool wait_for_abort(pid_t child) {
  if (child == -1) {
    perror("fork");
    return false;
  }
  int status;
  pid_t waited;
  do {
    waited = waitpid(child, &status, 0);
  } while (waited == -1 && errno == EINTR);
  if (waited == -1) {
    perror("waitpid");
    return false;
  }
  return WIFSIGNALED(status) && WTERMSIG(status) == SIGABRT;
}

#endif
