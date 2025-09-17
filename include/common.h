#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

/* ASCII 문자 정의 */
#define QUEEN_CHAR 'Q'
#define EMPTY_CHAR '.'
#define HORIZONTAL_LINE '-'
#define VERTICAL_LINE '|'
#define CORNER_CHAR '+'

/* 상수 정의 */
#define MAX_BOARD_SIZE 20
#define MIN_BOARD_SIZE 4
#define DEFAULT_TIMEOUT 30

/* 결과 코드 */
typedef enum {
    NQUEEN_SUCCESS = 0,
    NQUEEN_ERROR_INVALID_INPUT = -1,
    NQUEEN_ERROR_MEMORY = -2,
    NQUEEN_ERROR_TIMEOUT = -3,
    NQUEEN_ERROR_CANCELLED = -4,
    NQUEEN_CONTINUE = 1
} NQueenResult;

/* 메모리 안전 함수들 */
void* safe_malloc(size_t size);
void* safe_calloc(size_t count, size_t size);
void safe_free(void* ptr);

/* 오류 메시지 함수 */
const char* nqueen_strerror(NQueenResult result);
void print_error(const char* message);

#endif