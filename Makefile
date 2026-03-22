CC := gcc
CFLAGS := -std=c11 -Wall -Werror

BUILD_DIR := build
SRC_DIR := src
TEST_DIR := tests

all: $(BUILD_DIR)/csv2json $(BUILD_DIR)/tests

TEST_OBJS := $(BUILD_DIR)/tests.o $(BUILD_DIR)/HashTable.o
SRC_OBJS := $(BUILD_DIR)/csv2json.o $(BUILD_DIR)/Flags.o $(BUILD_DIR)/FieldMatchState.o $(BUILD_DIR)/LLString.o $(BUILD_DIR)/HashTable.o $(BUILD_DIR)/ProcessFirstLine.o

# build csv2json executable

$(BUILD_DIR)/csv2json: $(SRC_OBJS)
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC_OBJS) -o $(BUILD_DIR)/csv2json

$(BUILD_DIR)/csv2json.o: $(SRC_DIR)/main.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/main.c -o $(BUILD_DIR)/csv2json.o

$(BUILD_DIR)/Flags.o: $(SRC_DIR)/Flags.c include/Flags.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/Flags.c -o $(BUILD_DIR)/Flags.o

$(BUILD_DIR)/FieldMatchState.o: $(SRC_DIR)/FieldMatchState.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/FieldMatchState.c -o $(BUILD_DIR)/FieldMatchState.o

$(BUILD_DIR)/ProcessFirstLine.o: $(SRC_DIR)/ProcessFirstLine.c include/ProcessFirstLine.h $(BUILD_DIR)/FieldMatchState.o
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/ProcessFirstLine.c -o $(BUILD_DIR)/ProcessFirstLine.o

$(BUILD_DIR)/LLString.o: $(SRC_DIR)/LLString.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/LLString.c -o $(BUILD_DIR)/LLString.o

# build test executable

$(BUILD_DIR)/tests: $(TEST_OBJS)
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(TEST_OBJS) -o $(BUILD_DIR)/tests

$(BUILD_DIR)/tests.o: $(TEST_DIR)/tests.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(TEST_DIR)/tests.c -o $(BUILD_DIR)/tests.o

# shared objects

$(BUILD_DIR)/HashTable.o: $(SRC_DIR)/HashTable.c include/HashTable.h
	$(CC) $(CFLAGS) -c $(SRC_DIR)/HashTable.c -o $(BUILD_DIR)/HashTable.o

clean:
	rm -rf $(BUILD_DIR)
