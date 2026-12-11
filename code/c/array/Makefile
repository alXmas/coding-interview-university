CC := cc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -g -O1 -fsanitize=address,undefined
LDFLAGS := -fsanitize=address,undefined
TARGET := array_test
SRCS := array.c array_test.c

.PHONY: all test debug clean

all: $(TARGET)

$(TARGET): $(SRCS) array.h test_help.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

test: $(TARGET)
	./$(TARGET)

debug: $(TARGET)
	lldb ./$(TARGET)

clean:
	rm -rf $(TARGET) $(TARGET).dSYM
