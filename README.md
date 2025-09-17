# N-Queen Problem Solver

ASCII-based N-Queen problem solver written in C using only standard ASCII characters.

## Features

- **Pure ASCII Output**: Uses only standard ASCII characters (Q, ., +, -, |)
- **Backtracking Algorithm**: Efficient recursive backtracking implementation
- **Multiple Search Modes**: Find first solution or all solutions
- **Progress Visualization**: Real-time search progress with ASCII progress bar
- **Performance Statistics**: Detailed timing and node count statistics
- **Flexible CLI**: Comprehensive command-line interface

## ASCII Characters Used

- `Q` = Queen
- `.` = Empty square
- `+` = Corner characters for board borders
- `-` = Horizontal border lines
- `|` = Vertical border lines

## Quick Start

### Build the program:
```bash
make
```

### Run examples:
```bash
# Find all 4-Queen solutions (2 solutions)
./build/bin/nqueen 4

# Find all 8-Queen solutions (92 solutions)
./build/bin/nqueen 8

# Find only first solution
./build/bin/nqueen --first 8

# Find up to 5 solutions with verbose output
./build/bin/nqueen --max 5 --verbose 8
```

## Usage

```
nqueen [OPTIONS] [SIZE]

ARGUMENTS:
    SIZE    Board size (default: 8, range: 4-20)

OPTIONS:
    -h, --help         Show help message
    -v, --version      Show version information
    -a, --all          Find all solutions (default behavior)
    -f, --first        Find only first solution
    -q, --quiet        Disable progress display
    --verbose          Enable verbose output
    -n, --number SIZE  Set board size
    --max COUNT        Maximum number of solutions to find
```

## Examples

### Basic Usage
```bash
# Find all 4-Queen solutions (2 solutions)
./build/bin/nqueen 4

# Find all 8-Queen solutions (92 solutions)
./build/bin/nqueen 8
```

### Find First Solution Only
```bash
# Find first 4-Queen solution only
./build/bin/nqueen --first 4

# Find first 8-Queen solution only
./build/bin/nqueen -f 8
```

### Limited Search
```bash
# Find up to 5 solutions for 8-Queen
./build/bin/nqueen --max 5 8
```

### Verbose Output
```bash
# Detailed output with statistics
./build/bin/nqueen --verbose 4
```

## Sample Output

```
 _   _        ___
| \ | |      / _ \
|  \| |_____| | | |_   _  ___  ___ _ __
| . ` |_____| | | | | | |/ _ \/ _ \ '_ \
| |\  |     | |_| | |_| |  __/  __/ | | |
|_| \_|      \__\_\\__,_|\___|\___\_| |_|

      ASCII N-Queen Problem Solver
==========================================

Configuration:
Board size: 4x4
Search mode: All solutions

Starting N-Queen solver for 4x4 board...
Progress: [==================================================] 67 nodes

Search completed!

========================================
         N-QUEEN SOLVER RESULTS
========================================
Board size: 4x4
Search mode: Find all solutions

Total solutions found: 2

All solutions:

Found 2 solution(s):

Solution 1:
+-------+
|. Q . .|
|. . . Q|
|Q . . .|
|. . Q .|
+-------+
Queen positions: 2 4 1 3

Solution 2:
+-------+
|. . Q .|
|Q . . .|
|. . . Q|
|. Q . .|
+-------+
Queen positions: 3 1 4 2

Performance Summary:
==================
Solutions: 2
Time: 0.001 seconds
Nodes: 17
Backtracks: 15
Speed: 17000 nodes/second
First solution found at: 0.001 seconds

========================================
```

## Build Options

```bash
# Standard build
make

# Debug build with symbols
make debug

# Optimized release build
make release

# Clean build files
make clean

# Run tests
make test

# Quick test
make quicktest

# Install system-wide
make install

# Static analysis
make analyze

# Memory leak check (requires Valgrind)
make memcheck
```

## Project Structure

```
N-Queen/
├── src/                    # Source code
│   ├── main.c             # Main program
│   ├── common.c           # Common utilities
│   ├── board.c            # Board data structure
│   ├── solution.c         # Solution management
│   ├── statistics.c       # Performance statistics
│   ├── backtrack.c        # Backtracking algorithm
│   ├── nqueen_solver.c    # Main solver
│   └── cli.c              # Command-line interface
├── include/               # Header files
├── docs/                  # Design documentation
├── build/                 # Build output
├── Makefile              # Build system
└── README.md             # This file
```

## Algorithm

The solver uses a **recursive backtracking algorithm** with the following optimizations:

1. **Efficient Conflict Detection**: Uses boolean arrays to track attacked columns and diagonals
2. **Early Pruning**: Immediately backtracks when no valid moves are available
3. **Progress Tracking**: Real-time progress updates for long-running searches
4. **Memory Efficient**: Minimal memory usage with O(N) space complexity

## Performance

Expected performance for different board sizes:

| N | Solutions | Expected Time |
|---|-----------|---------------|
| 4 | 2 | < 1ms |
| 8 | 92 | < 100ms |
| 10 | 724 | < 1s |
| 12 | 14,200 | < 10s |

## Requirements

- C compiler (GCC, Clang, or compatible)
- Make build system
- Standard C library
- POSIX-compatible system (Linux, macOS, WSL)

## Compilation

The program uses C99 standard and should compile on any modern C compiler:

```bash
gcc -std=c99 -Wall -Wextra -O2 -Iinclude src/*.c -o nqueen
```

## License

This project is open source. Feel free to use, modify, and distribute.

## Contributing

Contributions are welcome! Areas for improvement:

- Additional optimization techniques
- Parallel processing support
- More output formats
- Performance benchmarking
- Extended test suite