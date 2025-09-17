#include "board.h"

NQueenResult board_create(Board** board, int size) {
    if (!board || size < MIN_BOARD_SIZE || size > MAX_BOARD_SIZE) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    *board = safe_malloc(sizeof(Board));
    (*board)->size = size;
    (*board)->queens_placed = 0;

    (*board)->queen_positions = safe_malloc(size * sizeof(int));
    (*board)->col_attacked = safe_calloc(size, sizeof(bool));
    (*board)->diag1_attacked = safe_calloc(2 * size - 1, sizeof(bool));
    (*board)->diag2_attacked = safe_calloc(2 * size - 1, sizeof(bool));

    for (int i = 0; i < size; i++) {
        (*board)->queen_positions[i] = -1;
    }

    return NQUEEN_SUCCESS;
}

void board_destroy(Board* board) {
    if (board) {
        safe_free(board->queen_positions);
        safe_free(board->col_attacked);
        safe_free(board->diag1_attacked);
        safe_free(board->diag2_attacked);
        safe_free(board);
    }
}

void board_reset(Board* board) {
    if (!board) return;

    board->queens_placed = 0;

    for (int i = 0; i < board->size; i++) {
        board->queen_positions[i] = -1;
        board->col_attacked[i] = false;
    }

    for (int i = 0; i < 2 * board->size - 1; i++) {
        board->diag1_attacked[i] = false;
        board->diag2_attacked[i] = false;
    }
}

NQueenResult board_place_queen(Board* board, int row, int col) {
    if (!board || row < 0 || row >= board->size || col < 0 || col >= board->size) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    if (board->queen_positions[row] != -1) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    if (!board_is_safe(board, row, col)) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    board->queen_positions[row] = col;
    board->col_attacked[col] = true;
    board->diag1_attacked[row + col] = true;
    board->diag2_attacked[row - col + board->size - 1] = true;
    board->queens_placed++;

    return NQUEEN_SUCCESS;
}

NQueenResult board_remove_queen(Board* board, int row, int col) {
    if (!board || row < 0 || row >= board->size || col < 0 || col >= board->size) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    if (board->queen_positions[row] != col) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    board->queen_positions[row] = -1;
    board->col_attacked[col] = false;
    board->diag1_attacked[row + col] = false;
    board->diag2_attacked[row - col + board->size - 1] = false;
    board->queens_placed--;

    return NQUEEN_SUCCESS;
}

bool board_is_safe(const Board* board, int row, int col) {
    if (!board || row < 0 || row >= board->size || col < 0 || col >= board->size) {
        return false;
    }

    return !board->col_attacked[col] &&
           !board->diag1_attacked[row + col] &&
           !board->diag2_attacked[row - col + board->size - 1];
}

bool board_is_complete(const Board* board) {
    return board && board->queens_placed == board->size;
}

int board_get_queen_position(const Board* board, int row) {
    if (!board || row < 0 || row >= board->size) {
        return -1;
    }
    return board->queen_positions[row];
}

void board_get_solution(const Board* board, int* solution) {
    if (!board || !solution) return;

    for (int i = 0; i < board->size; i++) {
        solution[i] = board->queen_positions[i];
    }
}

void board_print(const Board* board) {
    if (!board) return;

    for (int row = 0; row < board->size; row++) {
        for (int col = 0; col < board->size; col++) {
            if (board->queen_positions[row] == col) {
                printf("%c ", QUEEN_CHAR);
            } else {
                printf("%c ", EMPTY_CHAR);
            }
        }
        printf("\n");
    }
}

void board_print_with_border(const Board* board) {
    if (!board) return;

    /* 상단 경계 */
    printf("%c", CORNER_CHAR);
    for (int col = 0; col < board->size * 2 - 1; col++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c\n", CORNER_CHAR);

    /* 보드 내용 */
    for (int row = 0; row < board->size; row++) {
        printf("%c", VERTICAL_LINE);
        for (int col = 0; col < board->size; col++) {
            if (board->queen_positions[row] == col) {
                printf("%c", QUEEN_CHAR);
            } else {
                printf("%c", EMPTY_CHAR);
            }
            if (col < board->size - 1) {
                printf(" ");
            }
        }
        printf("%c\n", VERTICAL_LINE);
    }

    /* 하단 경계 */
    printf("%c", CORNER_CHAR);
    for (int col = 0; col < board->size * 2 - 1; col++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c\n", CORNER_CHAR);
}

void board_print_solution_number(const Board* board, int solution_num) {
    if (!board) return;

    printf("Solution %d:\n", solution_num);
    board_print_with_border(board);
    printf("\n");
}