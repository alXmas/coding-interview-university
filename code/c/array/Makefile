BUILD_DIR ?= build
DEBUG_BUILD_DIR ?= build-debug
.PHONY: test build gdb

test: build
	ctest --test-dir "$(BUILD_DIR)" --output-on-failure

build:
	cmake -S . -B "$(BUILD_DIR)" -DBUILD_TESTING=ON
	cmake --build "$(BUILD_DIR)"

gdb:
	cmake -S . -B "$(DEBUG_BUILD_DIR)" -DBUILD_TESTING=ON -DCMAKE_BUILD_TYPE=Debug
	cmake --build "$(DEBUG_BUILD_DIR)"
	gdb -q -tui --args "$(DEBUG_BUILD_DIR)/array_test"
