#ifndef STATISTICS_H
#define STATISTICS_H

#include "common.h"

typedef struct {
    /* 탐색 통계 */
    unsigned long long nodes_visited;      /* 방문한 노드 수 */
    unsigned long long backtrack_count;    /* 백트래킹 횟수 */

    /* 시간 통계 */
    clock_t start_time;                    /* 시작 시간 */
    clock_t end_time;                      /* 종료 시간 */
    double elapsed_seconds;                /* 경과 시간 (초) */

    /* 해 통계 */
    int solutions_found;                   /* 발견된 해 개수 */
    double first_solution_time;            /* 첫 번째 해 발견 시간 */
} Statistics;

/* 통계 라이프사이클 */
NQueenResult stats_create(Statistics** stats);
void stats_destroy(Statistics* stats);
void stats_reset(Statistics* stats);

/* 시간 측정 */
void stats_start_timer(Statistics* stats);
void stats_stop_timer(Statistics* stats);
double stats_get_elapsed_time(const Statistics* stats);

/* 카운터 업데이트 */
void stats_increment_nodes(Statistics* stats);
void stats_increment_backtracks(Statistics* stats);
void stats_add_solution(Statistics* stats);

/* ASCII로 통계 출력 */
void stats_print(const Statistics* stats);
void stats_print_summary(const Statistics* stats);

#endif