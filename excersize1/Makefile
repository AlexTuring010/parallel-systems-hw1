# Compiler
CC = gcc
CFLAGS = -Wall -Wextra -O0 -pthread -Iincludes

# Directories
SRCDIR = src
BINDIR = bin

# Files
TARGET = $(BINDIR)/montecarlo
SRC = $(SRCDIR)/montecarlo.c $(SRCDIR)/my_rand.c

# Rules
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -rf $(BINDIR)/*
