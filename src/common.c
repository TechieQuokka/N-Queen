#include "common.h"

void* safe_malloc(size_t size) {
    void* ptr = malloc(size);
    if (!ptr && size > 0) {
        fprintf(stderr, "Memory allocation failed: %zu bytes\n", size);
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void* safe_calloc(size_t count, size_t size) {
    void* ptr = calloc(count, size);
    if (!ptr && count > 0 && size > 0) {
        fprintf(stderr, "Memory allocation failed: %zu * %zu bytes\n", count, size);
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void safe_free(void* ptr) {
    if (ptr) {
        free(ptr);
    }
}

const char* nqueen_strerror(NQueenResult result) {
    switch (result) {
        case NQUEEN_SUCCESS:
            return "Success";
        case NQUEEN_ERROR_INVALID_INPUT:
            return "Invalid input";
        case NQUEEN_ERROR_MEMORY:
            return "Memory allocation error";
        case NQUEEN_ERROR_TIMEOUT:
            return "Operation timed out";
        case NQUEEN_ERROR_CANCELLED:
            return "Operation cancelled";
        case NQUEEN_CONTINUE:
            return "Continue";
        default:
            return "Unknown error";
    }
}

void print_error(const char* message) {
    fprintf(stderr, "Error: %s\n", message);
}