CC ?= gcc
CFLAGS := -std=c17 -O2 -Wall -Wextra -Werror -pedantic -Iinclude
SRCS := src/ring.c src/heap.c src/dedup.c
TARGET := build/test_compactor.exe

.PHONY: test clean

test: $(TARGET)
	.\build\test_compactor.exe

$(TARGET): $(SRCS) tests/test_compactor.c
	@if not exist build mkdir build
	$(CC) $(CFLAGS) $(SRCS) tests/test_compactor.c -o $(TARGET)

clean:
	@if exist build rmdir /s /q build
