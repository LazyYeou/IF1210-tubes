BUILD_DIR := build
TARGET := $(BUILD_DIR)/alprog1
CC ?= gcc
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -Iheader
SRC := $(shell find src -name "*.c")
CONFIG_DIR ?= config/

.PHONY: all build run clean

all: build

build:
	@echo "build dengan gcc..."
	@mkdir -p $(BUILD_DIR)
	@$(CC) $(CFLAGS) $(SRC) -o $(TARGET) -lm
	@echo "build selesai: $(TARGET)"

run: build
	./$(TARGET) $(CONFIG_DIR)

clean:
	rm -rf $(BUILD_DIR)
