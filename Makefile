CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = student_management
SRCS = student_management.c
OBJS = $(SRCS:.c=.o)

# Default target
all: $(TARGET)

# Compile the executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile source files to object files
%.o: %.c
	$(CC) $(CFLAGS) -c $<

# Run the program
run: $(TARGET)
	./$(TARGET)

# Clean compiled files
clean:
	rm -f $(OBJS) $(TARGET) students.dat

# Help target
help:
	@echo "Available targets:"
	@echo "  make          - Compile the program"
	@echo "  make run      - Compile and run the program"
	@echo "  make clean    - Remove compiled files and data"
	@echo "  make help     - Show this help message"

.PHONY: all run clean help
