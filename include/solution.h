#ifndef SOLUTION_H
#define SOLUTION_H

#include "common.h"

/* 단일 해 구조체 */
typedef struct {
    int* positions;          /* 퀸 위치 배열 */
    int size;                /* 보드 크기 */
    double discovery_time;   /* 발견 시간 */
} Solution;

/* 해 집합 구조체 */
typedef struct {
    Solution** solutions;    /* 해 배열 */
    int count;              /* 현재 해 개수 */
    int capacity;           /* 최대 용량 */
} SolutionSet;

/* 해 집합 라이프사이클 */
NQueenResult solution_set_create(SolutionSet** set, int initial_capacity);
void solution_set_destroy(SolutionSet* set);
NQueenResult solution_set_resize(SolutionSet* set, int new_capacity);

/* 해 관리 */
NQueenResult solution_set_add(SolutionSet* set, const int* positions, int size);
void solution_set_clear(SolutionSet* set);

/* 해 접근 */
const Solution* solution_set_get(const SolutionSet* set, int index);
int solution_set_count(const SolutionSet* set);

/* ASCII로 해 출력 */
void solution_print(const Solution* solution);
void solution_print_with_number(const Solution* solution, int number);
void solution_set_print_all(const SolutionSet* set);
void solution_set_print_summary(const SolutionSet* set);

/* 해 검증 */
bool solution_is_valid(const Solution* solution);
bool solution_set_validate_all(const SolutionSet* set);

#endif