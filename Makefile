CC := gcc
CFLAGS := -std=c11 -Wall -Werror

BUILD_DIR := build
SRC_DIR := src
TEST_DIR := tests

OBJS := $(BUILD_DIR)/tests.o $(BUILD_DIR)/HashTable.o

$(BUILD_DIR)/csv2json: $(SRC_DIR)/main.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/csv2json $(SRC_DIR)/main.c

$(BUILD_DIR)/tests: $(OBJS)
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(OBJS) -o $(BUILD_DIR)/tests

$(BUILD_DIR)/tests.o: $(TEST_DIR)/tests.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(TEST_SRC) -c $(TEST_DIR)/tests.c -o $(BUILD_DIR)/tests.o

$(BUILD_DIR)/HashTable.o: $(SRC_DIR)/HashTable.c include/HashTable.h
	$(CC) $(CFLAGS) $(TEST_SRC) -c $(SRC_DIR)/HashTable.c -o $(BUILD_DIR)/HashTable.o

clean:
	rm -rf $(BUILD_DIR)
