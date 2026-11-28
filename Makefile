
CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LIBS = -lm

SRC = src/main.c src/algorithm.c src/utilities.c
TEST_SRC = tests/test.c src/algorithm.c src/utilities.c

TARGET = antenna_analyzer
TEST_TARGET = test_analyzer

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_SRC)
	$(CC) $(CFLAGS) $(TEST_SRC) -o $(TEST_TARGET) $(LIBS)

clean:
	rm -f $(TARGET) $(TEST_TARGET)

.PHONY: all test clean
