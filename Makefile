CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 $(shell pkg-config --cflags raylib)
LDFLAGS = $(shell pkg-config --libs raylib)
SRC_DIR = src
BUILD_DIR = build

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
TARGET = $(BUILD_DIR)/heap-viz

.PHONY: all clean run watch

all: $(TARGET)

$(TARGET): $(OBJS)
	@$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

run: $(TARGET)
	@./$(TARGET)

watch: all
	@./$(TARGET) & echo $$! > $(BUILD_DIR)/.watch.pid
	@echo "Watching $(SRC_DIR)/ for changes..."
	@trap 'kill $$(cat $(BUILD_DIR)/.watch.pid) 2>/dev/null; rm -f $(BUILD_DIR)/.watch.pid; exit 0' INT TERM; \
	fswatch -l 0.5 -o $(SRC_DIR) | while read -r _; do \
		kill $$(cat $(BUILD_DIR)/.watch.pid) 2>/dev/null; \
		echo "Rebuilding..."; \
		if $(MAKE) --no-print-directory all; then \
			./$(TARGET) & echo $$! > $(BUILD_DIR)/.watch.pid; \
		fi; \
	done

clean:
	rm -rf $(BUILD_DIR)
