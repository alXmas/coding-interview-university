BUILD_DIR ?= build
SCENARIOS := unallocated reserved populated at
LINE_GOALS := $(foreach goal,$(MAKECMDGOALS),$(if $(findstring :,$(goal)),$(goal)))
LINE_TARGETS := $(subst :,\:,$(strip $(LINE_GOALS)))

export CHECK

.PHONY: test build $(SCENARIOS) $(LINE_TARGETS)

ifneq ($(LINE_TARGETS),)
test: $(LINE_TARGETS)
else
test: build
	"$(BUILD_DIR)/array_test" $${CHECK:+"$$CHECK"}
endif

$(SCENARIOS) $(LINE_TARGETS): build
	"$(BUILD_DIR)/array_test" "$@"

build:
	cmake -S . -B "$(BUILD_DIR)" -DBUILD_TESTING=ON
	cmake --build "$(BUILD_DIR)"
