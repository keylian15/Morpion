SHELL = cmd.exe

CC      = gcc
CFLAGS  = -Wall -Wextra -Wshadow -std=c99
TARGET  = main.exe

SRC = $(wildcard *.c)
OBJ = $(SRC:.c=.o)
HEADERS = $(wildcard *.h)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	del /Q $(TARGET) $(OBJ) 2>nul

.PHONY: all run clean