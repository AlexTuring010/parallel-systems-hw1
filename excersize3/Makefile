# Compiler
CC = gcc
CFLAGS = -Wall -Wextra -O0 -pthread -Iincludes

# Directories
SRCDIR = src
BINDIR = bin

# Files
TARGET = $(BINDIR)/array_increasing
IMPROVED_TARGET = $(BINDIR)/array_increasing_improved
SRC = $(SRCDIR)/array_increasing.c
IMPROVED_SRC = $(SRCDIR)/array_increasing_improved.c

# Rules
all: $(TARGET) $(IMPROVED_TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^

$(IMPROVED_TARGET): $(IMPROVED_SRC)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -rf $(BINDIR)/*
