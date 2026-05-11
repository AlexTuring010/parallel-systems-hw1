# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -O0 -pthread -Iincludes

# Output directory for binaries
BIN_DIR = bin

# Source directory
SRC_DIR = src

# Source files for pth_ll_rwl_a and pth_ll_rwl_b
SRCS_A = $(SRC_DIR)/pth_ll_rwl.c $(SRC_DIR)/my_rand.c $(SRC_DIR)/my_rwlock_a.c
SRCS_B = $(SRC_DIR)/pth_ll_rwl.c $(SRC_DIR)/my_rand.c $(SRC_DIR)/my_rwlock_b.c

# Executables
EXEC_A = $(BIN_DIR)/pth_ll_rwl_a
EXEC_B = $(BIN_DIR)/pth_ll_rwl_b

# Default target
all: $(EXEC_A) $(EXEC_B)

# Rule to build pth_ll_rwl_a
$(EXEC_A): $(SRCS_A)
	$(CC) $(CFLAGS) $(SRCS_A) -o $(EXEC_A)

# Rule to build pth_ll_rwl_b
$(EXEC_B): $(SRCS_B)
	$(CC) $(CFLAGS) $(SRCS_B) -o $(EXEC_B)

# Clean target to remove binaries
clean:
	rm -f $(EXEC_A) $(EXEC_B)

# PHONY targets
.PHONY: all clean
