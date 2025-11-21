# Makefile for Connect 4 game
# Builds the Connect 4 executable from .vscode/main.c, .vscode/board.c, .vscode/game.c

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
EXECUTABLE = connect4
LDFLAGS = -Wl,--subsystem,console

# Source directory
SRCDIR = .vscode

# Source files
SOURCES = $(SRCDIR)/main.c $(SRCDIR)/board.c $(SRCDIR)/game.c
HEADERS = $(SRCDIR)/board.h $(SRCDIR)/game.h

# Object files (derived from source files)
OBJECTS = $(SRCDIR)/main.o $(SRCDIR)/board.o $(SRCDIR)/game.o

# Default target: build the executable
all: $(EXECUTABLE)


# Link object files into executable
$(EXECUTABLE): $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(EXECUTABLE) $(OBJECTS)
	@echo "Build complete: $(EXECUTABLE)"

# Compile each .c file into .o object file
$(SRCDIR)/%.o: $(SRCDIR)/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean: remove object files and executable
clean:
	rm -f $(OBJECTS) $(EXECUTABLE)
	@echo "Cleaned up object files and executable"

# Rebuild: clean and rebuild from scratch
rebuild: clean all

# Run the executable
run: $(EXECUTABLE)
	./$(EXECUTABLE)

# Phony targets (not files)
.PHONY: all clean rebuild run
