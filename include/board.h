#ifndef BOARD_H
#define BOARD_H

#include "common.h"

typedef struct {
    int size;
    int* queen_positions;    /* 각 행의 퀸 위치 (-1: 퀸 없음) */
    bool* col_attacked;      /* 각 열의 공격 여부 */
    bool* diag1_attacked;    /* 주대각선 공격 여부 (row + col) */
    bool* diag2_attacked;    /* 반대각선 공격 여부 (row - col + size - 1) */
    int queens_placed;       /* 배치된 퀸의 개수 */
} Board;

/* 보드 라이프사이클 */
NQueenResult board_create(Board** board, int size);
void board_destroy(Board* board);
void board_reset(Board* board);

/* 퀸 배치/제거 */
NQueenResult board_place_queen(Board* board, int row, int col);
NQueenResult board_remove_queen(Board* board, int row, int col);
bool board_is_safe(const Board* board, int row, int col);

/* 보드 상태 조회 */
bool board_is_complete(const Board* board);
int board_get_queen_position(const Board* board, int row);
void board_get_solution(const Board* board, int* solution);

/* ASCII로 보드 출력 */
void board_print(const Board* board);
void board_print_with_border(const Board* board);
void board_print_solution_number(const Board* board, int solution_num);

#endif