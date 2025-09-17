#ifndef BACKTRACK_H
#define BACKTRACK_H

#include "common.h"
#include "board.h"
#include "solution.h"
#include "statistics.h"

/* 백트래킹 설정 */
typedef struct {
    Board* board;
    SolutionSet* solutions;
    Statistics* stats;
    bool find_all_solutions;    /* 모든 해 찾기 여부 */
    bool show_progress;         /* 진행률 표시 여부 */
    int max_solutions;          /* 최대 해 개수 (0: 무제한) */
} BacktrackConfig;

/* 백트래킹 함수들 */
NQueenResult backtrack_solve(BacktrackConfig* config);
NQueenResult backtrack_recursive(BacktrackConfig* config, int row);

/* 진행률 표시 함수 */
void show_search_progress(int current_row, int total_rows, unsigned long long nodes);

#endif