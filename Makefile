CC = gcc
CFLAGS = -Wall -Wextra -O2 -g
INCLUDES = -Iinclude

BUILD = build

SRC = src/main.c src/kvstore.c src/hash.c src/aof.c
OBJ = $(patsubst src/%.c, $(BUILD)/%.o, $(SRC))

TARGET = kvstore

all: | $(BUILD) $(TARGET)

$(BUILD):
	mkdir -p $(BUILD)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

$(BUILD)/%.o: src/%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(BUILD)/*.o $(TARGET)
