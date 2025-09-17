#include "common.h"
#include "cli.h"
#include "nqueen_solver.h"

int main(int argc, char* argv[]) {
    CLIOptions options;
    NQueenSolver* solver = NULL;
    NQueenResult result;

    /* 명령행 인수 파싱 */
    result = cli_parse_arguments(argc, argv, &options);
    if (result != NQUEEN_SUCCESS) {
        cli_print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    /* 도움말 출력 */
    if (options.help) {
        cli_print_help(argv[0]);
        return EXIT_SUCCESS;
    }

    /* 버전 정보 출력 */
    if (options.version) {
        cli_print_version();
        return EXIT_SUCCESS;
    }

    /* 옵션 검증 */
    result = cli_validate_options(&options);
    if (result != NQUEEN_SUCCESS) {
        return EXIT_FAILURE;
    }

    /* 배너 출력 */
    if (options.show_progress) {
        cli_print_banner();
    }

    /* 솔버 설정 */
    SolverConfig config = {
        .board_size = options.board_size,
        .find_all_solutions = options.find_all,
        .show_progress = options.show_progress,
        .verbose = options.verbose,
        .max_solutions = options.max_solutions
    };

    /* 솔버 생성 */
    result = nqueen_solver_create(&solver, &config);
    if (result != NQUEEN_SUCCESS) {
        fprintf(stderr, "Failed to create solver: %s\n", nqueen_strerror(result));
        return EXIT_FAILURE;
    }

    printf("\nConfiguration:\n");
    printf("Board size: %dx%d\n", config.board_size, config.board_size);
    printf("Search mode: %s\n", config.find_all_solutions ? "All solutions" : "First solution");
    if (config.max_solutions > 0) {
        printf("Max solutions: %d\n", config.max_solutions);
    }
    printf("\n");

    /* N-Queen 문제 해결 */
    result = nqueen_solver_solve(solver);

    if (result == NQUEEN_SUCCESS) {
        /* 결과 출력 */
        nqueen_solver_print_results(solver);
    } else {
        fprintf(stderr, "Solver failed: %s\n", nqueen_strerror(result));
        nqueen_solver_destroy(solver);
        return EXIT_FAILURE;
    }

    /* 정리 */
    nqueen_solver_destroy(solver);

    return EXIT_SUCCESS;
}