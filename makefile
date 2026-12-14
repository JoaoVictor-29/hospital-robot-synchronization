CC = gcc

CFLAGS = -Wall -Wextra -Wstrict-prototypes -g -pthread -Iinclude

SRC = src/main.c src/robo.c src/corredor.c
HEADERS = include/robo.h include/corredor.h

TARGET = corredor

ROBOS = 32

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

exeRobos: $(TARGET)
	valgrind --leak-check=full --error-exitcode=1 ./$(TARGET) $(ROBOS)

clean:
	rm -f $(TARGET)

.PHONY: all exeRobos clean