cmake_minimum_required(VERSION 3.20)
project(array_proj LANGUAGES C)

add_library(array STATIC array.c)

include(CTest)
if(BUILD_TESTING)
  add_executable(array_test array_test.c)
  target_link_libraries(array_test PRIVATE array)
  add_test(NAME array.unallocated COMMAND array_test unallocated)
  add_test(NAME array.reserved COMMAND array_test reserved)
  add_test(NAME array.populated COMMAND array_test populated)
endif()

