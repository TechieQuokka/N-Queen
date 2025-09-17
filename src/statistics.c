#include "statistics.h"

NQueenResult stats_create(Statistics** stats) {
    if (!stats) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    *stats = safe_malloc(sizeof(Statistics));
    stats_reset(*stats);

    return NQUEEN_SUCCESS;
}

void stats_destroy(Statistics* stats) {
    safe_free(stats);
}

void stats_reset(Statistics* stats) {
    if (!stats) return;

    stats->nodes_visited = 0;
    stats->backtrack_count = 0;
    stats->start_time = 0;
    stats->end_time = 0;
    stats->elapsed_seconds = 0.0;
    stats->solutions_found = 0;
    stats->first_solution_time = 0.0;
}

void stats_start_timer(Statistics* stats) {
    if (!stats) return;

    stats->start_time = clock();
}

void stats_stop_timer(Statistics* stats) {
    if (!stats) return;

    stats->end_time = clock();
    stats->elapsed_seconds = (double)(stats->end_time - stats->start_time) / CLOCKS_PER_SEC;
}

double stats_get_elapsed_time(const Statistics* stats) {
    if (!stats) return 0.0;

    if (stats->end_time > 0) {
        return stats->elapsed_seconds;
    } else {
        clock_t current_time = clock();
        return (double)(current_time - stats->start_time) / CLOCKS_PER_SEC;
    }
}

void stats_increment_nodes(Statistics* stats) {
    if (stats) {
        stats->nodes_visited++;
    }
}

void stats_increment_backtracks(Statistics* stats) {
    if (stats) {
        stats->backtrack_count++;
    }
}

void stats_add_solution(Statistics* stats) {
    if (!stats) return;

    stats->solutions_found++;

    if (stats->solutions_found == 1) {
        stats->first_solution_time = stats_get_elapsed_time(stats);
    }
}

void stats_print(const Statistics* stats) {
    if (!stats) return;

    printf("\n");
    printf("+-----------------------------+\n");
    printf("|        STATISTICS           |\n");
    printf("+-----------------------------+\n");
    printf("| Solutions found: %10d |\n", stats->solutions_found);
    printf("| Nodes visited:   %10llu |\n", stats->nodes_visited);
    printf("| Backtracks:      %10llu |\n", stats->backtrack_count);
    printf("| Elapsed time:    %10.3f |\n", stats->elapsed_seconds);

    if (stats->solutions_found > 0) {
        printf("| First solution:  %10.3f |\n", stats->first_solution_time);
    }

    if (stats->elapsed_seconds > 0) {
        double nodes_per_sec = stats->nodes_visited / stats->elapsed_seconds;
        printf("| Nodes/second:    %10.0f |\n", nodes_per_sec);
    }

    printf("+-----------------------------+\n");
}

void stats_print_summary(const Statistics* stats) {
    if (!stats) return;

    printf("Performance Summary:\n");
    printf("==================\n");
    printf("Solutions: %d\n", stats->solutions_found);
    printf("Time: %.3f seconds\n", stats->elapsed_seconds);
    printf("Nodes: %llu\n", stats->nodes_visited);
    printf("Backtracks: %llu\n", stats->backtrack_count);

    if (stats->elapsed_seconds > 0) {
        printf("Speed: %.0f nodes/second\n", stats->nodes_visited / stats->elapsed_seconds);
    }

    if (stats->solutions_found > 0) {
        printf("First solution found at: %.3f seconds\n", stats->first_solution_time);
    }

    printf("\n");
}