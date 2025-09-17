# N-Queen Solver Makefile
# ASCII-based N-Queen problem solver

# Compiler and flags
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2 -g
INCLUDES = -Iinclude
SRCDIR = src
OBJDIR = build/obj
BINDIR = build/bin
TESTDIR = tests

# Target executable
TARGET = nqueen
EXECUTABLE = $(BINDIR)/$(TARGET)

# Source files
SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# Default target
all: directories $(EXECUTABLE)

# Create necessary directories
directories:
	@mkdir -p $(OBJDIR) $(BINDIR)

# Build the main executable
$(EXECUTABLE): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@
	@echo "Build complete: $(EXECUTABLE)"

# Compile source files to object files
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Install (copy to system directory)
install: $(EXECUTABLE)
	@echo "Installing $(TARGET)..."
	sudo cp $(EXECUTABLE) /usr/local/bin/
	@echo "Installation complete. Run '$(TARGET) --help' for usage."

# Clean build files
clean:
	rm -rf build/
	@echo "Clean complete"

# Debug build
debug: CFLAGS = -std=c99 -Wall -Wextra -O0 -g -DDEBUG
debug: clean directories $(EXECUTABLE)

# Release build (optimized)
release: CFLAGS = -std=c99 -Wall -Wextra -O3 -DNDEBUG
release: clean directories $(EXECUTABLE)

# Static analysis
analyze:
	@echo "Running static analysis..."
	cppcheck --enable=all --inconclusive --std=c99 $(SRCDIR)

# Memory check (requires Valgrind)
memcheck: $(EXECUTABLE)
	@echo "Running memory check..."
	valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all $(EXECUTABLE) 8

# Test targets
test: $(EXECUTABLE)
	@echo "Running tests..."
	@echo "Testing 4-Queen (should find 2 solutions):"
	$(EXECUTABLE) --all 4
	@echo ""
	@echo "Testing 8-Queen (should find 92 solutions):"
	$(EXECUTABLE) --max 5 --all 8

# Quick test
quicktest: $(EXECUTABLE)
	@echo "Quick test - solving 4-Queen problem:"
	$(EXECUTABLE) 4

# Show help
help:
	@echo "N-Queen Solver Build System"
	@echo "=========================="
	@echo ""
	@echo "Available targets:"
	@echo "  all       - Build the executable (default)"
	@echo "  clean     - Remove build files"
	@echo "  debug     - Build with debug symbols"
	@echo "  release   - Build optimized version"
	@echo "  install   - Install to /usr/local/bin"
	@echo "  test      - Run comprehensive tests"
	@echo "  quicktest - Run quick 4-Queen test"
	@echo "  analyze   - Run static analysis"
	@echo "  memcheck  - Run memory leak check"
	@echo "  help      - Show this help"
	@echo ""
	@echo "Examples:"
	@echo "  make              # Build the program"
	@echo "  make test         # Run tests"
	@echo "  make release      # Build optimized version"
	@echo "  make install      # Install system-wide"

# Show project info
info:
	@echo "N-Queen Solver Project Information"
	@echo "================================="
	@echo "Language: C (C99 standard)"
	@echo "ASCII Characters Used:"
	@echo "  Q = Queen"
	@echo "  . = Empty square"
	@echo "  +, -, | = Board borders"
	@echo ""
	@echo "Source files:"
	@for file in $(SOURCES); do echo "  $$file"; done
	@echo ""
	@echo "Features:"
	@echo "  - ASCII-only output (no Unicode)"
	@echo "  - Backtracking algorithm"
	@echo "  - Progress visualization"
	@echo "  - Performance statistics"
	@echo "  - Multiple solution modes"

# Show usage examples
examples: $(EXECUTABLE)
	@echo "N-Queen Solver Usage Examples"
	@echo "============================="
	@echo ""
	@echo "Basic usage:"
	@echo "  $(EXECUTABLE) 4              # Solve 4-Queen problem"
	@echo "  $(EXECUTABLE) 8              # Solve 8-Queen problem"
	@echo ""
	@echo "Find all solutions:"
	@echo "  $(EXECUTABLE) --all 4        # Find all 4-Queen solutions"
	@echo "  $(EXECUTABLE) -a 8           # Find all 8-Queen solutions"
	@echo ""
	@echo "Limit solutions:"
	@echo "  $(EXECUTABLE) --max 5 --all 8  # Find up to 5 solutions"
	@echo ""
	@echo "Verbose output:"
	@echo "  $(EXECUTABLE) --verbose 4    # Detailed output"
	@echo ""
	@echo "Quiet mode:"
	@echo "  $(EXECUTABLE) --quiet 8      # No progress display"
	@echo ""
	@echo "Get help:"
	@echo "  $(EXECUTABLE) --help         # Show help message"
	@echo "  $(EXECUTABLE) --version      # Show version info"

.PHONY: all directories clean debug release install test quicktest analyze memcheck help info examples