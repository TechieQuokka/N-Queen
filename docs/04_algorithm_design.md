# N-Queen 알고리즘 설계 및 최적화 전략

## 1. 알고리즘 개요

### 1.1 문제 특성 분석
- **상태 공간**: N×N 체스판에서 N개 퀸의 가능한 모든 배치
- **제약 조건**: 퀸들이 서로 공격하지 않아야 함
- **목적**: 유효한 배치를 하나 또는 모두 찾기
- **복잡도**: 기본적으로 O(N!) 시간 복잡도

### 1.2 알고리즘 선택 근거
- **백트래킹**: 체계적인 상태 공간 탐색
- **가지치기**: 불필요한 탐색 조기 차단
- **휴리스틱**: 탐색 순서 최적화
- **대칭성**: 중복 계산 제거

## 2. 기본 백트래킹 알고리즘

### 2.1 알고리즘 의사코드
```
algorithm solve_nqueens(board, row):
    if row == N:
        return solution_found(board)

    for col in 0 to N-1:
        if is_safe(board, row, col):
            place_queen(board, row, col)

            if solve_nqueens(board, row + 1):
                return true

            remove_queen(board, row, col)

    return false
```

### 2.2 안전성 검사 함수
```c
bool is_safe(const Board* board, int row, int col) {
    // 1. 같은 열에 다른 퀸이 있는지 확인
    for (int i = 0; i < row; i++) {
        if (board->queen_positions[i] == col) {
            return false;
        }
    }

    // 2. 대각선 공격 확인
    for (int i = 0; i < row; i++) {
        int queen_col = board->queen_positions[i];

        // 주대각선 (\)
        if (abs(i - row) == abs(queen_col - col)) {
            return false;
        }
    }

    return true;
}
```

### 2.3 복잡도 분석
- **시간 복잡도**: O(N!)
- **공간 복잡도**: O(N) - 재귀 스택
- **실제 성능**: 가지치기로 인해 실제로는 더 빠름

## 3. 최적화 전략

### 3.1 비트마스크 최적화

#### 3.1.1 개념
- 배열 대신 비트 연산으로 공격 위치 추적
- 메모리 사용량 감소 및 연산 속도 향상

#### 3.1.2 구현
```c
typedef struct {
    uint32_t col_mask;          // 열 마스크
    uint32_t diag1_mask;        // 주대각선 마스크 (\)
    uint32_t diag2_mask;        // 반대각선 마스크 (/)
} BitBoard;

bool is_safe_bitmask(const BitBoard* board, int row, int col) {
    uint32_t col_bit = 1U << col;
    uint32_t diag1_bit = 1U << (row + col);
    uint32_t diag2_bit = 1U << (row - col + MAX_N - 1);

    return !(board->col_mask & col_bit) &&
           !(board->diag1_mask & diag1_bit) &&
           !(board->diag2_mask & diag2_bit);
}

void place_queen_bitmask(BitBoard* board, int row, int col) {
    uint32_t col_bit = 1U << col;
    uint32_t diag1_bit = 1U << (row + col);
    uint32_t diag2_bit = 1U << (row - col + MAX_N - 1);

    board->col_mask |= col_bit;
    board->diag1_mask |= diag1_bit;
    board->diag2_mask |= diag2_bit;
}
```

### 3.2 반복적 백트래킹

#### 3.2.1 스택 기반 구현
```c
typedef struct {
    int row;
    int col;
    uint32_t col_mask;
    uint32_t diag1_mask;
    uint32_t diag2_mask;
} StackFrame;

NQueenResult solve_iterative(Board* board) {
    StackFrame stack[MAX_N];
    int stack_top = 0;

    // 초기 상태 설정
    stack[0] = (StackFrame){0, 0, 0, 0, 0};

    while (stack_top >= 0) {
        StackFrame* frame = &stack[stack_top];

        if (frame->row == board->size) {
            // 해 발견
            record_solution(board, stack, stack_top);
            stack_top--;
            continue;
        }

        bool found_move = false;
        for (int col = frame->col; col < board->size; col++) {
            if (is_safe_with_masks(frame, col)) {
                // 다음 레벨로 진행
                place_queen_with_masks(frame, col);
                stack_top++;
                stack[stack_top] = create_next_frame(frame, col);
                found_move = true;
                break;
            }
        }

        if (!found_move) {
            // 백트래킹
            stack_top--;
            if (stack_top >= 0) {
                stack[stack_top].col++;
            }
        }
    }

    return NQUEEN_SUCCESS;
}
```

### 3.3 대칭성 활용

#### 3.3.1 회전 대칭
- N×N 보드는 90도씩 4번 회전 가능
- 첫 번째 퀸을 보드의 1/4 영역에만 배치
- 나머지 해는 회전으로 생성

```c
void generate_rotated_solutions(const int* base_solution, int n, SolutionSet* solutions) {
    int rotated[MAX_N];

    // 90도 회전
    for (int i = 0; i < n; i++) {
        rotated[i] = n - 1 - base_solution[n - 1 - i];
    }
    solution_set_add(solutions, rotated, n);

    // 180도 회전
    for (int i = 0; i < n; i++) {
        rotated[i] = n - 1 - base_solution[n - 1 - i];
    }
    solution_set_add(solutions, rotated, n);

    // 270도 회전
    for (int i = 0; i < n; i++) {
        rotated[i] = base_solution[i];
    }
    solution_set_add(solutions, rotated, n);
}
```

#### 3.3.2 반사 대칭
- 수직/수평 반사로 추가 해 생성
- 대칭해가 기존 해와 동일한지 확인 필요

### 3.4 휴리스틱 최적화

#### 3.4.1 Most Constrained Variable (MCV)
- 가장 제약이 많은 위치부터 탐색
- 실패를 빨리 발견하여 가지치기 효과

```c
int find_most_constrained_row(const Board* board) {
    int min_options = board->size + 1;
    int best_row = -1;

    for (int row = 0; row < board->size; row++) {
        if (board->queen_positions[row] == -1) {
            int options = count_safe_positions(board, row);
            if (options < min_options) {
                min_options = options;
                best_row = row;
            }
        }
    }

    return best_row;
}

int count_safe_positions(const Board* board, int row) {
    int count = 0;
    for (int col = 0; col < board->size; col++) {
        if (board_is_safe(board, row, col)) {
            count++;
        }
    }
    return count;
}
```

#### 3.4.2 Least Constraining Value (LCV)
- 다른 위치의 선택지를 가장 적게 제약하는 값 선택

```c
int find_least_constraining_col(const Board* board, int row) {
    int best_col = -1;
    int min_constraints = INT_MAX;

    for (int col = 0; col < board->size; col++) {
        if (board_is_safe(board, row, col)) {
            int constraints = count_future_constraints(board, row, col);
            if (constraints < min_constraints) {
                min_constraints = constraints;
                best_col = col;
            }
        }
    }

    return best_col;
}
```

### 3.5 메모이제이션

#### 3.5.1 상태 해싱
```c
typedef struct {
    uint64_t hash;
    bool has_solution;
    int first_solution[MAX_N];
} MemoEntry;

uint64_t compute_board_hash(const Board* board) {
    uint64_t hash = 0;
    for (int i = 0; i < board->size; i++) {
        if (board->queen_positions[i] != -1) {
            hash = hash * 31 + board->queen_positions[i];
        }
    }
    return hash;
}

bool lookup_memo(const Board* board, int* solution) {
    uint64_t hash = compute_board_hash(board);
    MemoEntry* entry = memo_table[hash % MEMO_TABLE_SIZE];

    if (entry && entry->hash == hash) {
        if (entry->has_solution) {
            memcpy(solution, entry->first_solution, sizeof(int) * board->size);
            return true;
        }
        return false;  // 이미 해가 없다고 확인됨
    }

    return false;  // 캐시 미스
}
```

## 4. 고급 최적화 기법

### 4.1 병렬 처리

#### 4.1.1 작업 분할
```c
typedef struct {
    int thread_id;
    int start_col;
    int end_col;
    SolutionSet* local_solutions;
    Statistics* local_stats;
} ThreadData;

void* parallel_solve_worker(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    Board* local_board;
    board_create(&local_board, global_board_size);

    // 첫 번째 행의 할당된 열 범위에서 시작
    for (int col = data->start_col; col < data->end_col; col++) {
        board_reset(local_board);
        board_place_queen(local_board, 0, col);

        solve_recursive(local_board, 1, data->local_solutions, data->local_stats);
    }

    board_destroy(local_board);
    return NULL;
}
```

#### 4.1.2 동적 부하 분산
```c
typedef struct {
    Queue* work_queue;
    mutex_t queue_mutex;
    condition_t work_available;
    volatile bool finished;
} WorkStealing;

void dynamic_load_balancing(int num_threads) {
    WorkStealing ws;
    initialize_work_stealing(&ws);

    // 초기 작업 생성
    for (int col = 0; col < board_size; col++) {
        WorkItem* item = create_work_item(0, col);
        queue_push(ws.work_queue, item);
    }

    // 워커 스레드 시작
    pthread_t threads[num_threads];
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, work_stealing_worker, &ws);
    }

    // 완료 대기
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
}
```

### 4.2 SIMD 최적화

#### 4.2.1 벡터화된 안전성 검사
```c
#ifdef __AVX2__
#include <immintrin.h>

bool is_safe_simd(const Board* board, int row, int col) {
    __m256i row_vec = _mm256_set1_epi32(row);
    __m256i col_vec = _mm256_set1_epi32(col);

    // 8개씩 병렬로 처리
    for (int i = 0; i < row; i += 8) {
        __m256i queen_rows = _mm256_loadu_si256((__m256i*)&board->queen_positions[i]);
        __m256i queen_cols = _mm256_loadu_si256((__m256i*)&board->queen_cols[i]);

        // 대각선 검사를 벡터화
        __m256i diag1 = _mm256_sub_epi32(row_vec, _mm256_set1_epi32(i));
        __m256i diag2 = _mm256_sub_epi32(col_vec, queen_cols);

        __m256i abs_diag1 = _mm256_abs_epi32(diag1);
        __m256i abs_diag2 = _mm256_abs_epi32(diag2);

        __m256i conflict = _mm256_cmpeq_epi32(abs_diag1, abs_diag2);

        if (!_mm256_testz_si256(conflict, conflict)) {
            return false;
        }
    }

    return true;
}
#endif
```

### 4.3 캐시 친화적 데이터 구조

#### 4.3.1 메모리 레이아웃 최적화
```c
// 캐시 라인에 맞춘 구조체 정렬
typedef struct __attribute__((aligned(64))) {
    int queen_positions[MAX_N];     // 64바이트 캐시 라인
    uint32_t col_mask;
    uint32_t diag1_mask;
    uint32_t diag2_mask;
    int size;
    int queens_placed;
    char padding[40];               // 캐시 라인 정렬
} OptimizedBoard;

// 프리페칭을 통한 성능 향상
void prefetch_next_positions(const Board* board, int row) {
    for (int col = 0; col < board->size; col += CACHE_LINE_SIZE / sizeof(int)) {
        __builtin_prefetch(&board->queen_positions[col], 0, 3);
    }
}
```

## 5. 알고리즘 선택 전략

### 5.1 문제 크기별 최적 알고리즘

| N 범위 | 권장 알고리즘 | 최적화 기법 | 예상 성능 |
|--------|--------------|-------------|-----------|
| 4-8 | 기본 백트래킹 | 비트마스크 | < 1ms |
| 9-12 | 휴리스틱 백트래킹 | MCV + LCV | < 100ms |
| 13-16 | 대칭성 활용 | 회전/반사 | < 10s |
| 17-20 | 병렬 처리 | 멀티스레드 | < 5분 |
| 21+ | 분산 처리 | 클러스터 | 시간별 |

### 5.2 적응적 알고리즘 선택
```c
typedef enum {
    ALGORITHM_BASIC,
    ALGORITHM_OPTIMIZED,
    ALGORITHM_PARALLEL,
    ALGORITHM_DISTRIBUTED
} AlgorithmType;

AlgorithmType select_algorithm(int n, int timeout, int num_cores) {
    if (n <= 8) {
        return ALGORITHM_BASIC;
    } else if (n <= 16) {
        return ALGORITHM_OPTIMIZED;
    } else if (num_cores > 1 && n <= 20) {
        return ALGORITHM_PARALLEL;
    } else {
        return ALGORITHM_DISTRIBUTED;
    }
}
```

## 6. 성능 측정 및 분석

### 6.1 벤치마크 메트릭
- **처리량**: 초당 방문 노드 수
- **효율성**: 백트래킹 비율
- **메모리 효율성**: 바이트당 노드 수
- **확장성**: 코어 수 대비 성능 향상

### 6.2 프로파일링 도구
```c
#define PROFILE_START(name) \
    do { \
        clock_t start_##name = clock(); \
        printf("Starting %s...\n", #name);

#define PROFILE_END(name) \
        clock_t end_##name = clock(); \
        double time_##name = ((double)(end_##name - start_##name)) / CLOCKS_PER_SEC; \
        printf("%s took %.3f seconds\n", #name, time_##name); \
    } while(0)

// 사용 예시
PROFILE_START(backtrack_solve);
result = backtrack_solve(board);
PROFILE_END(backtrack_solve);
```

### 6.3 성능 최적화 가이드라인
1. **측정 우선**: 최적화 전 성능 측정
2. **병목 지점 식별**: 프로파일러로 핫스팟 찾기
3. **점진적 개선**: 한 번에 하나의 최적화
4. **검증**: 최적화 후 정확성 확인
5. **문서화**: 변경 사항과 성능 개선 기록

## 7. 알고리즘 확장성

### 7.1 다른 백트래킹 문제로의 확장
- **Sudoku**: 제약 조건 변경으로 적용 가능
- **Graph Coloring**: 인접성 검사로 확장
- **Scheduling**: 시간 제약으로 변형

### 7.2 하이브리드 접근법
- **유전 알고리즘**: 초기 해 생성에 활용
- **시뮬레이션 어닐링**: 지역 최적화 결합
- **기계 학습**: 휴리스틱 학습으로 개선