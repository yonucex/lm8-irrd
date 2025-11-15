# Makefile for LM8-IRRD Modbus Library

CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99
AR = ar
ARFLAGS = rcs

# Library name
LIB_NAME = liblm8_modbus.a

# Source files
LIB_SOURCES = lm8_modbus.c lm8_serial.c
LIB_OBJECTS = $(LIB_SOURCES:.c=.o)

# Example files
EXAMPLE_SOURCES = example_usage.c
EXAMPLE_OBJECTS = $(EXAMPLE_SOURCES:.c=.o)
EXAMPLE_EXEC = example_usage

# Real-world controller
CONTROLLER_SOURCES = lm8_controller.c
CONTROLLER_OBJECTS = $(CONTROLLER_SOURCES:.c=.o)
CONTROLLER_EXEC = lm8_controller

# Header files
HEADERS = lm8_modbus.h lm8_serial.h

# Default target
all: $(LIB_NAME) $(EXAMPLE_EXEC) $(CONTROLLER_EXEC)

# Build static library
$(LIB_NAME): $(LIB_OBJECTS)
	@echo "Creating static library: $@"
	$(AR) $(ARFLAGS) $@ $^

# Build example executable
$(EXAMPLE_EXEC): $(EXAMPLE_OBJECTS) $(LIB_NAME)
	@echo "Building example: $@"
	$(CC) $(CFLAGS) -o $@ $< -L. -llm8_modbus -lm

# Build controller executable
$(CONTROLLER_EXEC): $(CONTROLLER_OBJECTS) $(LIB_NAME)
	@echo "Building controller: $@"
	$(CC) $(CFLAGS) -o $@ $< -L. -llm8_modbus -lm

# Compile source files
%.o: %.c $(HEADERS)
	@echo "Compiling: $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Run example
run: $(EXAMPLE_EXEC)
	@echo "Running example..."
	./$(EXAMPLE_EXEC)

# Clean build files
clean:
	@echo "Cleaning..."
	rm -f $(LIB_OBJECTS) $(EXAMPLE_OBJECTS) $(CONTROLLER_OBJECTS) $(LIB_NAME) $(EXAMPLE_EXEC) $(CONTROLLER_EXEC)

# Install library (optional)
install: $(LIB_NAME)
	@echo "Installing library..."
	install -d /usr/local/lib
	install -m 644 $(LIB_NAME) /usr/local/lib
	install -d /usr/local/include
	install -m 644 $(HEADERS) /usr/local/include

# Uninstall library (optional)
uninstall:
	@echo "Uninstalling library..."
	rm -f /usr/local/lib/$(LIB_NAME)
	rm -f /usr/local/include/lm8_modbus.h

.PHONY: all clean run install uninstall
