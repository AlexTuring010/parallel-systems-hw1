# Compiler
CC = gcc
CFLAGS = -Wall -Wextra -O0 -pthread -Iincludes

# Directories
SRCDIR = src
BINDIR = bin

# Files
TARGET = $(BINDIR)/mutex_vs_atomic
SRC = $(SRCDIR)/mutex_vs_atomic.c

# Rules
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -rf $(BINDIR)/*
