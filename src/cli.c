#include "cli.h"

static void set_default_options(CLIOptions* options) {
    options->board_size = 8;
    options->find_all = true;  /* 기본값을 모든 해 찾기로 변경 */
    options->verbose = false;
    options->show_progress = true;
    options->help = false;
    options->version = false;
    options->max_solutions = 0;
}

NQueenResult cli_parse_arguments(int argc, char* argv[], CLIOptions* options) {
    if (!options) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    set_default_options(options);

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            options->help = true;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            options->version = true;
        } else if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--all") == 0) {
            options->find_all = true;
        } else if (strcmp(argv[i], "-f") == 0 || strcmp(argv[i], "--first") == 0) {
            options->find_all = false;
        } else if (strcmp(argv[i], "--verbose") == 0) {
            options->verbose = true;
        } else if (strcmp(argv[i], "-q") == 0 || strcmp(argv[i], "--quiet") == 0) {
            options->show_progress = false;
        } else if (strcmp(argv[i], "-n") == 0 || strcmp(argv[i], "--number") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: Option %s requires an argument\n", argv[i]);
                return NQUEEN_ERROR_INVALID_INPUT;
            }
            i++;
            options->board_size = atoi(argv[i]);
            if (options->board_size <= 0) {
                fprintf(stderr, "Error: Invalid board size: %s\n", argv[i]);
                return NQUEEN_ERROR_INVALID_INPUT;
            }
        } else if (strcmp(argv[i], "--max") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: Option %s requires an argument\n", argv[i]);
                return NQUEEN_ERROR_INVALID_INPUT;
            }
            i++;
            options->max_solutions = atoi(argv[i]);
            if (options->max_solutions < 0) {
                fprintf(stderr, "Error: Invalid max solutions: %s\n", argv[i]);
                return NQUEEN_ERROR_INVALID_INPUT;
            }
        } else if (argv[i][0] == '-') {
            fprintf(stderr, "Error: Unknown option: %s\n", argv[i]);
            return NQUEEN_ERROR_INVALID_INPUT;
        } else {
            /* 위치 인수로 보드 크기 */
            options->board_size = atoi(argv[i]);
            if (options->board_size <= 0) {
                fprintf(stderr, "Error: Invalid board size: %s\n", argv[i]);
                return NQUEEN_ERROR_INVALID_INPUT;
            }
        }
    }

    return NQUEEN_SUCCESS;
}

void cli_print_help(const char* program_name) {
    printf("N-Queen Problem Solver\n");
    printf("======================\n\n");

    printf("USAGE:\n");
    printf("    %s [OPTIONS] [SIZE]\n\n", program_name ? program_name : "nqueen");

    printf("ARGUMENTS:\n");
    printf("    SIZE    Board size (default: 8, range: %d-%d)\n\n", MIN_BOARD_SIZE, MAX_BOARD_SIZE);

    printf("OPTIONS:\n");
    printf("    -h, --help         Show this help message\n");
    printf("    -v, --version      Show version information\n");
    printf("    -a, --all          Find all solutions (default behavior)\n");
    printf("    -f, --first        Find only first solution\n");
    printf("    -q, --quiet        Disable progress display\n");
    printf("    --verbose          Enable verbose output\n");
    printf("    -n, --number SIZE  Set board size\n");
    printf("    --max COUNT        Maximum number of solutions to find\n\n");

    printf("EXAMPLES:\n");
    printf("    %s 4              Find all 4-Queen solutions (2 solutions)\n", program_name ? program_name : "nqueen");
    printf("    %s 8              Find all 8-Queen solutions (92 solutions)\n", program_name ? program_name : "nqueen");
    printf("    %s --first 8      Find only first 8-Queen solution\n", program_name ? program_name : "nqueen");
    printf("    %s --max 5 8      Find up to 5 solutions for 8-Queen\n", program_name ? program_name : "nqueen");
    printf("    %s --verbose 4    Find all solutions with detailed output\n\n", program_name ? program_name : "nqueen");

    printf("ASCII OUTPUT:\n");
    printf("    Q = Queen\n");
    printf("    . = Empty square\n");
    printf("    +, -, | = Board borders\n\n");
}

void cli_print_version(void) {
    printf("N-Queen Solver v1.0\n");
    printf("ASCII-based N-Queen problem solver written in C\n");
    printf("Copyright (c) 2024\n");
}

void cli_print_usage(const char* program_name) {
    printf("Usage: %s [OPTIONS] [SIZE]\n", program_name ? program_name : "nqueen");
    printf("Try '%s --help' for more information.\n", program_name ? program_name : "nqueen");
}

NQueenResult cli_validate_options(const CLIOptions* options) {
    if (!options) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    if (options->board_size < MIN_BOARD_SIZE || options->board_size > MAX_BOARD_SIZE) {
        fprintf(stderr, "Error: Board size must be between %d and %d\n",
                MIN_BOARD_SIZE, MAX_BOARD_SIZE);
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    if (options->max_solutions < 0) {
        fprintf(stderr, "Error: Max solutions cannot be negative\n");
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    if (options->max_solutions > 0 && !options->find_all) {
        fprintf(stderr, "Warning: --max option only works with --all flag\n");
    }

    return NQUEEN_SUCCESS;
}

void cli_print_banner(void) {
    printf("\n");
    printf(" _   _        ___                         \n");
    printf("| \\ | |      / _ \\                        \n");
    printf("|  \\| |_____| | | |_   _  ___  ___ _ __   \n");
    printf("| . ` |_____| | | | | | |/ _ \\/ _ \\ '_ \\  \n");
    printf("| |\\  |     | |_| | |_| |  __/  __/ | | | \n");
    printf("|_| \\_|      \\__\\_\\\\__,_|\\___|\\___|_| |_| \n");
    printf("\n");
    printf("      ASCII N-Queen Problem Solver       \n");
    printf("==========================================\n");
}