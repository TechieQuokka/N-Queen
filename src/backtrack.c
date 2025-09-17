#include "backtrack.h"

static bool should_stop_search(const BacktrackConfig* config) {
    if (!config->find_all_solutions && solution_set_count(config->solutions) > 0) {
        return true;
    }

    if (config->max_solutions > 0 &&
        solution_set_count(config->solutions) >= config->max_solutions) {
        return true;
    }

    return false;
}

NQueenResult backtrack_solve(BacktrackConfig* config) {
    if (!config || !config->board || !config->solutions || !config->stats) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    stats_start_timer(config->stats);
    board_reset(config->board);

    printf("Starting N-Queen solver for %dx%d board...\n",
           config->board->size, config->board->size);

    if (config->show_progress) {
        printf("Search mode: %s\n",
               config->find_all_solutions ? "Find all solutions" : "Find first solution");
        printf("Progress: [");
        for (int i = 0; i < 50; i++) printf(" ");
        printf("]\r");
        printf("Progress: [");
        fflush(stdout);
    }

    NQueenResult result = backtrack_recursive(config, 0);

    if (config->show_progress) {
        printf("\n");
    }

    stats_stop_timer(config->stats);

    if (result == NQUEEN_SUCCESS || result == NQUEEN_CONTINUE) {
        printf("\nSearch completed!\n");
        return NQUEEN_SUCCESS;
    }

    return result;
}

NQueenResult backtrack_recursive(BacktrackConfig* config, int row) {
    stats_increment_nodes(config->stats);

    /* 진행률 표시 (매 1000 노드마다) */
    if (config->show_progress && config->stats->nodes_visited % 1000 == 0) {
        show_search_progress(row, config->board->size, config->stats->nodes_visited);
    }

    /* 기저 조건: 모든 퀸이 배치된 경우 */
    if (row == config->board->size) {
        int solution[MAX_BOARD_SIZE];
        board_get_solution(config->board, solution);

        NQueenResult result = solution_set_add(config->solutions, solution, config->board->size);
        if (result != NQUEEN_SUCCESS) {
            return result;
        }

        stats_add_solution(config->stats);

        if (config->show_progress) {
            printf("\nSolution %d found! ", solution_set_count(config->solutions));
            if (!config->find_all_solutions) {
                printf("(Search will stop)\n");
            } else {
                printf("(Continuing search...)\n");
            }
        }

        return should_stop_search(config) ? NQUEEN_SUCCESS : NQUEEN_CONTINUE;
    }

    /* 현재 행의 각 열에 퀸 배치 시도 */
    for (int col = 0; col < config->board->size; col++) {
        if (board_is_safe(config->board, row, col)) {
            /* 퀸 배치 */
            NQueenResult place_result = board_place_queen(config->board, row, col);
            if (place_result != NQUEEN_SUCCESS) {
                return place_result;
            }

            /* 다음 행으로 재귀 호출 */
            NQueenResult result = backtrack_recursive(config, row + 1);

            if (result != NQUEEN_CONTINUE) {
                /* 오류가 발생했거나 검색을 중단해야 하는 경우 */
                board_remove_queen(config->board, row, col);
                return result;
            }

            /* 퀸 제거 (백트래킹) */
            board_remove_queen(config->board, row, col);
        }
    }

    /* 현재 행에서 유효한 위치를 찾지 못한 경우 */
    stats_increment_backtracks(config->stats);
    return NQUEEN_CONTINUE;
}

void show_search_progress(int current_row, int total_rows, unsigned long long nodes) {
    static int last_progress = -1;

    int progress = (current_row * 50) / total_rows;

    if (progress != last_progress) {
        printf("\rProgress: [");

        for (int i = 0; i < progress; i++) {
            printf("=");
        }

        for (int i = progress; i < 50; i++) {
            printf(" ");
        }

        printf("] %llu nodes", nodes);
        fflush(stdout);

        last_progress = progress;
    }
}