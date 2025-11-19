# ================
#   SETTINGS
# ================

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 \
         -Iinclude -Isrc

LDFLAGS = -lglfw -lGL -lm -ldl -lpthread -lfreetype \
          -lX11 -lXrandr -lXinerama -lXcursor -lXi -lXxf86vm

SRC_DIR = src
OBJ_DIR = build
BIN = rubik4x4

# Все .c из src/
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

# ================
#   RULES
# ================

all: $(BIN)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN): $(OBJS)
	$(CC) $(OBJS) -o $(BIN) $(LDFLAGS)

run: $(BIN)
	./$(BIN)

debug: CFLAGS += -g -DDEBUG
debug: clean all

clean:
	rm -rf $(OBJ_DIR) $(BIN)

help:
	@echo "Targets:"
	@echo "  make          - Compile"
	@echo "  make run      - Compile and run"
	@echo "  make clean    - Clean build"
	@echo "  make debug    - Build with debug symbols"
