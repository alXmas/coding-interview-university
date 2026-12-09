BUILD_DIR ?= build
SCENARIOS := unallocated reserved populated at

export CHECK

.PHONY: test build $(SCENARIOS)

test: build
ifdef CHECK
	"$(BUILD_DIR)/array_test" "$$CHECK"
else
	"$(BUILD_DIR)/array_test"
endif

$(SCENARIOS): build
	"$(BUILD_DIR)/array_test" "$@"

build:
	cmake -S . -B "$(BUILD_DIR)" -DBUILD_TESTING=ON
	cmake --build "$(BUILD_DIR)"
