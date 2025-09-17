#include "solution.h"

static Solution* solution_create(const int* positions, int size) {
    Solution* solution = safe_malloc(sizeof(Solution));
    solution->size = size;
    solution->positions = safe_malloc(size * sizeof(int));
    solution->discovery_time = (double)clock() / CLOCKS_PER_SEC;

    for (int i = 0; i < size; i++) {
        solution->positions[i] = positions[i];
    }

    return solution;
}

static void solution_destroy(Solution* solution) {
    if (solution) {
        safe_free(solution->positions);
        safe_free(solution);
    }
}

NQueenResult solution_set_create(SolutionSet** set, int initial_capacity) {
    if (!set || initial_capacity <= 0) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    *set = safe_malloc(sizeof(SolutionSet));
    (*set)->solutions = safe_malloc(initial_capacity * sizeof(Solution*));
    (*set)->count = 0;
    (*set)->capacity = initial_capacity;

    return NQUEEN_SUCCESS;
}

void solution_set_destroy(SolutionSet* set) {
    if (set) {
        for (int i = 0; i < set->count; i++) {
            solution_destroy(set->solutions[i]);
        }
        safe_free(set->solutions);
        safe_free(set);
    }
}

NQueenResult solution_set_resize(SolutionSet* set, int new_capacity) {
    if (!set || new_capacity <= 0) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    Solution** new_solutions = safe_malloc(new_capacity * sizeof(Solution*));

    int copy_count = (new_capacity < set->count) ? new_capacity : set->count;
    for (int i = 0; i < copy_count; i++) {
        new_solutions[i] = set->solutions[i];
    }

    /* 용량이 줄어든 경우 초과 해들 정리 */
    for (int i = copy_count; i < set->count; i++) {
        solution_destroy(set->solutions[i]);
    }

    safe_free(set->solutions);
    set->solutions = new_solutions;
    set->capacity = new_capacity;
    if (set->count > new_capacity) {
        set->count = new_capacity;
    }

    return NQUEEN_SUCCESS;
}

NQueenResult solution_set_add(SolutionSet* set, const int* positions, int size) {
    if (!set || !positions || size <= 0) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    if (set->count >= set->capacity) {
        NQueenResult result = solution_set_resize(set, set->capacity * 2);
        if (result != NQUEEN_SUCCESS) {
            return result;
        }
    }

    set->solutions[set->count] = solution_create(positions, size);
    set->count++;

    return NQUEEN_SUCCESS;
}

void solution_set_clear(SolutionSet* set) {
    if (!set) return;

    for (int i = 0; i < set->count; i++) {
        solution_destroy(set->solutions[i]);
    }
    set->count = 0;
}

const Solution* solution_set_get(const SolutionSet* set, int index) {
    if (!set || index < 0 || index >= set->count) {
        return NULL;
    }
    return set->solutions[index];
}

int solution_set_count(const SolutionSet* set) {
    return set ? set->count : 0;
}

void solution_print(const Solution* solution) {
    if (!solution) return;

    /* 상단 경계 */
    printf("%c", CORNER_CHAR);
    for (int col = 0; col < solution->size * 2 - 1; col++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c\n", CORNER_CHAR);

    /* 보드 내용 */
    for (int row = 0; row < solution->size; row++) {
        printf("%c", VERTICAL_LINE);
        for (int col = 0; col < solution->size; col++) {
            if (solution->positions[row] == col) {
                printf("%c", QUEEN_CHAR);
            } else {
                printf("%c", EMPTY_CHAR);
            }
            if (col < solution->size - 1) {
                printf(" ");
            }
        }
        printf("%c\n", VERTICAL_LINE);
    }

    /* 하단 경계 */
    printf("%c", CORNER_CHAR);
    for (int col = 0; col < solution->size * 2 - 1; col++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c\n", CORNER_CHAR);
}

void solution_print_with_number(const Solution* solution, int number) {
    if (!solution) return;

    printf("Solution %d:\n", number);
    solution_print(solution);

    /* 퀸 위치를 숫자로도 표시 */
    printf("Queen positions: ");
    for (int i = 0; i < solution->size; i++) {
        printf("%d", solution->positions[i] + 1);  /* 1-based 인덱스 */
        if (i < solution->size - 1) {
            printf(" ");
        }
    }
    printf("\n\n");
}

void solution_set_print_all(const SolutionSet* set) {
    if (!set) return;

    printf("Found %d solution(s):\n\n", set->count);

    for (int i = 0; i < set->count; i++) {
        solution_print_with_number(set->solutions[i], i + 1);
    }
}

void solution_set_print_summary(const SolutionSet* set) {
    if (!set) return;

    printf("Total solutions found: %d\n", set->count);

    if (set->count > 0) {
        printf("Board size: %d\n", set->solutions[0]->size);

        if (set->count == 1) {
            printf("\nThe solution:\n");
            solution_print_with_number(set->solutions[0], 1);
        } else if (set->count <= 10) {
            printf("\nAll solutions:\n\n");
            solution_set_print_all(set);
        } else {
            printf("\nFirst solution:\n");
            solution_print_with_number(set->solutions[0], 1);
            printf("... and %d more solutions\n", set->count - 1);
        }
    }
}

bool solution_is_valid(const Solution* solution) {
    if (!solution || !solution->positions) {
        return false;
    }

    int size = solution->size;

    for (int i = 0; i < size; i++) {
        if (solution->positions[i] < 0 || solution->positions[i] >= size) {
            return false;
        }

        for (int j = i + 1; j < size; j++) {
            /* 같은 열 검사 */
            if (solution->positions[i] == solution->positions[j]) {
                return false;
            }

            /* 대각선 검사 */
            if (abs(i - j) == abs(solution->positions[i] - solution->positions[j])) {
                return false;
            }
        }
    }

    return true;
}

bool solution_set_validate_all(const SolutionSet* set) {
    if (!set) return false;

    for (int i = 0; i < set->count; i++) {
        if (!solution_is_valid(set->solutions[i])) {
            return false;
        }
    }

    return true;
}