#include "nqueen_solver.h"

NQueenResult nqueen_solver_create(NQueenSolver** solver, const SolverConfig* config) {
    if (!solver || !config) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    if (config->board_size < MIN_BOARD_SIZE || config->board_size > MAX_BOARD_SIZE) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    *solver = safe_malloc(sizeof(NQueenSolver));
    (*solver)->config = *config;

    /* 보드 생성 */
    NQueenResult result = board_create(&(*solver)->board, config->board_size);
    if (result != NQUEEN_SUCCESS) {
        safe_free(*solver);
        *solver = NULL;
        return result;
    }

    /* 해 집합 생성 */
    result = solution_set_create(&(*solver)->solutions, 10);
    if (result != NQUEEN_SUCCESS) {
        board_destroy((*solver)->board);
        safe_free(*solver);
        *solver = NULL;
        return result;
    }

    /* 통계 생성 */
    result = stats_create(&(*solver)->stats);
    if (result != NQUEEN_SUCCESS) {
        solution_set_destroy((*solver)->solutions);
        board_destroy((*solver)->board);
        safe_free(*solver);
        *solver = NULL;
        return result;
    }

    return NQUEEN_SUCCESS;
}

void nqueen_solver_destroy(NQueenSolver* solver) {
    if (solver) {
        stats_destroy(solver->stats);
        solution_set_destroy(solver->solutions);
        board_destroy(solver->board);
        safe_free(solver);
    }
}

NQueenResult nqueen_solver_solve(NQueenSolver* solver) {
    if (!solver) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    /* 해 집합 초기화 */
    solution_set_clear(solver->solutions);
    stats_reset(solver->stats);

    /* 백트래킹 설정 */
    BacktrackConfig backtrack_config = {
        .board = solver->board,
        .solutions = solver->solutions,
        .stats = solver->stats,
        .find_all_solutions = solver->config.find_all_solutions,
        .show_progress = solver->config.show_progress,
        .max_solutions = solver->config.max_solutions
    };

    /* 백트래킹 실행 */
    return backtrack_solve(&backtrack_config);
}

const SolutionSet* nqueen_solver_get_solutions(const NQueenSolver* solver) {
    return solver ? solver->solutions : NULL;
}

const Statistics* nqueen_solver_get_stats(const NQueenSolver* solver) {
    return solver ? solver->stats : NULL;
}

void nqueen_solver_print_results(const NQueenSolver* solver) {
    if (!solver) return;

    printf("\n");
    printf("========================================\n");
    printf("         N-QUEEN SOLVER RESULTS        \n");
    printf("========================================\n");

    printf("Board size: %dx%d\n", solver->config.board_size, solver->config.board_size);
    printf("Search mode: %s\n",
           solver->config.find_all_solutions ? "Find all solutions" : "Find first solution");

    const SolutionSet* solutions = solver->solutions;
    const Statistics* stats = solver->stats;

    if (solution_set_count(solutions) == 0) {
        printf("\nNo solutions found.\n");
    } else {
        printf("\n");
        if (solver->config.verbose) {
            solution_set_print_summary(solutions);
        } else {
            printf("Total solutions found: %d\n", solution_set_count(solutions));

            if (solution_set_count(solutions) == 1) {
                printf("\nThe solution:\n");
                solution_print_with_number(solution_set_get(solutions, 0), 1);
            } else if (solution_set_count(solutions) <= 4) {
                printf("\nAll solutions:\n\n");
                solution_set_print_all(solutions);
            } else {
                printf("\nFirst solution:\n");
                solution_print_with_number(solution_set_get(solutions, 0), 1);
                printf("... and %d more solutions\n", solution_set_count(solutions) - 1);
            }
        }
    }

    /* 통계 출력 */
    if (solver->config.verbose) {
        stats_print(stats);
    } else {
        stats_print_summary(stats);
    }

    printf("========================================\n");
}