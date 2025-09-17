#ifndef NQUEEN_SOLVER_H
#define NQUEEN_SOLVER_H

#include "common.h"
#include "board.h"
#include "solution.h"
#include "statistics.h"
#include "backtrack.h"

/* 솔버 설정 구조체 */
typedef struct {
    int board_size;              /* 보드 크기 */
    bool find_all_solutions;     /* 모든 해 찾기 여부 */
    bool show_progress;          /* 진행률 표시 여부 */
    bool verbose;                /* 상세 출력 여부 */
    int max_solutions;           /* 최대 해 개수 (0: 무제한) */
} SolverConfig;

/* 솔버 인스턴스 */
typedef struct {
    SolverConfig config;
    Board* board;
    SolutionSet* solutions;
    Statistics* stats;
} NQueenSolver;

/* 솔버 라이프사이클 */
NQueenResult nqueen_solver_create(NQueenSolver** solver, const SolverConfig* config);
void nqueen_solver_destroy(NQueenSolver* solver);

/* 메인 솔버 함수 */
NQueenResult nqueen_solver_solve(NQueenSolver* solver);

/* 결과 접근 */
const SolutionSet* nqueen_solver_get_solutions(const NQueenSolver* solver);
const Statistics* nqueen_solver_get_stats(const NQueenSolver* solver);

/* 결과 출력 */
void nqueen_solver_print_results(const NQueenSolver* solver);

#endif