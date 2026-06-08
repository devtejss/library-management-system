CC = gcc
CFLAGS = -Wall -Wextra -Iinclude

SRC = src/main.c src/book.c
TARGET = app

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
