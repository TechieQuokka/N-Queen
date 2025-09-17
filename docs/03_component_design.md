# N-Queen 컴포넌트 설계 및 인터페이스 정의

## 1. 컴포넌트 개요

### 1.1 컴포넌트 분류
- **Core Components**: 핵심 비즈니스 로직
- **Data Components**: 데이터 구조 및 관리
- **Utility Components**: 공통 유틸리티
- **Interface Components**: 사용자 인터페이스

### 1.2 설계 원칙
- **단일 책임**: 각 컴포넌트는 명확한 하나의 책임
- **느슨한 결합**: 컴포넌트 간 의존성 최소화
- **높은 응집도**: 관련 기능을 하나의 컴포넌트에 집중
- **재사용성**: 다른 백트래킹 문제에 활용 가능

## 2. Core Components

### 2.1 N-Queen Solver Component

#### 2.1.1 헤더 파일 (nqueen_solver.h)
```c
#ifndef NQUEEN_SOLVER_H
#define NQUEEN_SOLVER_H

#include "board.h"
#include "solution.h"
#include "stats.h"

// 솔버 설정 구조체
typedef struct {
    int board_size;                    // 보드 크기
    bool find_all_solutions;           // 모든 해 찾기 여부
    bool use_optimization;             // 최적화 사용 여부
    int timeout_seconds;               // 타임아웃 (초)
    SolutionCallback solution_callback; // 해 발견 콜백
    ProgressCallback progress_callback; // 진행률 콜백
    void* callback_context;            // 콜백 컨텍스트
} SolverConfig;

// 솔버 인스턴스
typedef struct NQueenSolver NQueenSolver;

// 솔버 라이프사이클
NQueenResult nqueen_solver_create(NQueenSolver** solver, const SolverConfig* config);
NQueenResult nqueen_solver_solve(NQueenSolver* solver, SolutionSet** solutions);
void nqueen_solver_destroy(NQueenSolver* solver);

// 솔버 상태 조회
Statistics* nqueen_solver_get_stats(const NQueenSolver* solver);
bool nqueen_solver_is_running(const NQueenSolver* solver);
void nqueen_solver_cancel(NQueenSolver* solver);

#endif
```

#### 2.1.2 구현 상세 (nqueen_solver.c)
```c
// 솔버 내부 구조체
struct NQueenSolver {
    SolverConfig config;
    Board* board;
    Statistics* stats;
    volatile bool cancelled;
    volatile bool running;
};

// 주요 메서드 구현
NQueenResult nqueen_solver_create(NQueenSolver** solver, const SolverConfig* config) {
    // 1. 메모리 할당
    // 2. 설정 검증
    // 3. 보드 초기화
    // 4. 통계 초기화
}

NQueenResult nqueen_solver_solve(NQueenSolver* solver, SolutionSet** solutions) {
    // 1. 상태 검증
    // 2. 백트래킹 시작
    // 3. 결과 수집
    // 4. 통계 업데이트
}
```

### 2.2 Backtracking Algorithm Component

#### 2.2.1 헤더 파일 (backtrack.h)
```c
#ifndef BACKTRACK_H
#define BACKTRACK_H

#include "board.h"
#include "solution.h"

// 백트래킹 컨텍스트
typedef struct {
    Board* board;
    SolutionSet* solutions;
    Statistics* stats;
    SolutionCallback callback;
    void* callback_context;
    volatile bool* cancelled;
} BacktrackContext;

// 백트래킹 함수들
NQueenResult backtrack_solve(BacktrackContext* context);
NQueenResult backtrack_recursive(BacktrackContext* context, int row);
NQueenResult backtrack_iterative(BacktrackContext* context);

// 최적화된 백트래킹
NQueenResult backtrack_with_pruning(BacktrackContext* context);
NQueenResult backtrack_with_symmetry(BacktrackContext* context);

#endif
```

#### 2.2.2 핵심 알고리즘
```c
// 재귀적 백트래킹
NQueenResult backtrack_recursive(BacktrackContext* context, int row) {
    // 베이스 케이스: 모든 퀸 배치 완료
    if (row == context->board->size) {
        return handle_solution_found(context);
    }

    // 각 열에 퀸 배치 시도
    for (int col = 0; col < context->board->size; col++) {
        if (board_is_safe(context->board, row, col)) {
            board_place_queen(context->board, row, col);

            NQueenResult result = backtrack_recursive(context, row + 1);
            if (result != NQUEEN_SUCCESS && result != NQUEEN_CONTINUE) {
                board_remove_queen(context->board, row, col);
                return result;
            }

            board_remove_queen(context->board, row, col);

            // 취소 요청 확인
            if (*context->cancelled) {
                return NQUEEN_CANCELLED;
            }
        }
        context->stats->nodes_visited++;
    }

    context->stats->backtrack_count++;
    return NQUEEN_CONTINUE;
}
```

## 3. Data Components

### 3.1 Board Component

#### 3.1.1 헤더 파일 (board.h)
```c
#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>

// 보드 구조체
typedef struct {
    int size;                    // 보드 크기
    int* queen_positions;        // 각 행의 퀸 위치 (-1: 배치 안됨)
    bool* col_attacked;          // 각 열의 공격 여부
    bool* diag1_attacked;        // 주대각선 공격 여부
    bool* diag2_attacked;        // 반대각선 공격 여부
    int queens_placed;           // 배치된 퀸의 개수
} Board;

// 보드 라이프사이클
NQueenResult board_create(Board** board, int size);
void board_destroy(Board* board);
NQueenResult board_copy(const Board* src, Board** dst);
void board_reset(Board* board);

// 퀸 배치/제거
NQueenResult board_place_queen(Board* board, int row, int col);
NQueenResult board_remove_queen(Board* board, int row, int col);
bool board_is_safe(const Board* board, int row, int col);

// 보드 상태 조회
bool board_is_complete(const Board* board);
int board_get_queen_position(const Board* board, int row);
void board_get_solution(const Board* board, int* solution);

// 보드 출력
void board_print(const Board* board);
void board_print_with_format(const Board* board, char queen_char, char empty_char);

#endif
```

#### 3.1.2 최적화된 공격 검사
```c
// 비트마스크를 이용한 빠른 공격 검사
typedef struct {
    int size;
    uint32_t col_mask;           // 열 마스크
    uint32_t diag1_mask;         // 주대각선 마스크
    uint32_t diag2_mask;         // 반대각선 마스크
} FastBoard;

bool fast_board_is_safe(const FastBoard* board, int row, int col) {
    uint32_t col_bit = 1U << col;
    uint32_t diag1_bit = 1U << (row + col);
    uint32_t diag2_bit = 1U << (row - col + board->size - 1);

    return !(board->col_mask & col_bit) &&
           !(board->diag1_mask & diag1_bit) &&
           !(board->diag2_mask & diag2_bit);
}
```

### 3.2 Solution Component

#### 3.2.1 헤더 파일 (solution.h)
```c
#ifndef SOLUTION_H
#define SOLUTION_H

// 단일 해 구조체
typedef struct {
    int* positions;              // 퀸 위치 배열
    int size;                    // 보드 크기
    double discovery_time;       // 발견 시간
} Solution;

// 해 집합 구조체
typedef struct {
    Solution** solutions;        // 해 배열
    int count;                   // 현재 해 개수
    int capacity;                // 최대 용량
    bool owns_solutions;         // 해 소유권 여부
} SolutionSet;

// 콜백 함수 타입
typedef void (*SolutionCallback)(const int* solution, int size, void* context);

// 해 집합 라이프사이클
NQueenResult solution_set_create(SolutionSet** set, int initial_capacity);
void solution_set_destroy(SolutionSet* set);
NQueenResult solution_set_resize(SolutionSet* set, int new_capacity);

// 해 관리
NQueenResult solution_set_add(SolutionSet* set, const int* positions, int size);
NQueenResult solution_set_remove(SolutionSet* set, int index);
void solution_set_clear(SolutionSet* set);

// 해 접근
const Solution* solution_set_get(const SolutionSet* set, int index);
int solution_set_count(const SolutionSet* set);

// 해 출력
void solution_print(const Solution* solution);
void solution_set_print_all(const SolutionSet* set);
void solution_set_print_summary(const SolutionSet* set);

// 해 검증
bool solution_is_valid(const Solution* solution);
bool solution_set_validate_all(const SolutionSet* set);

#endif
```

### 3.3 Statistics Component

#### 3.3.1 헤더 파일 (stats.h)
```c
#ifndef STATS_H
#define STATS_H

#include <time.h>

// 통계 정보 구조체
typedef struct {
    // 탐색 통계
    unsigned long long nodes_visited;      // 방문한 노드 수
    unsigned long long backtrack_count;    // 백트래킹 횟수
    unsigned long long pruned_branches;    // 가지치기된 브랜치 수

    // 시간 통계
    clock_t start_time;                    // 시작 시간
    clock_t end_time;                      // 종료 시간
    double elapsed_seconds;                // 경과 시간 (초)

    // 메모리 통계
    size_t memory_allocated;               // 할당된 메모리
    size_t peak_memory;                    // 최대 메모리 사용량

    // 해 통계
    int solutions_found;                   // 발견된 해 개수
    double first_solution_time;            // 첫 번째 해 발견 시간
    double average_solution_time;          // 평균 해 발견 시간

    // 최적화 통계
    int symmetry_reductions;               // 대칭성으로 인한 감소
    int heuristic_hits;                    // 휴리스틱 적중 횟수
} Statistics;

// 통계 라이프사이클
NQueenResult stats_create(Statistics** stats);
void stats_destroy(Statistics* stats);
void stats_reset(Statistics* stats);

// 시간 측정
void stats_start_timer(Statistics* stats);
void stats_stop_timer(Statistics* stats);
double stats_get_elapsed_time(const Statistics* stats);

// 카운터 업데이트
void stats_increment_nodes(Statistics* stats);
void stats_increment_backtracks(Statistics* stats);
void stats_increment_pruning(Statistics* stats);
void stats_add_solution(Statistics* stats);

// 메모리 추적
void stats_track_memory(Statistics* stats, size_t allocated);
void stats_track_peak_memory(Statistics* stats);

// 통계 출력
void stats_print(const Statistics* stats);
void stats_print_summary(const Statistics* stats);
void stats_print_detailed(const Statistics* stats);

#endif
```

## 4. Utility Components

### 4.1 Memory Management Component

#### 4.1.1 헤더 파일 (memory.h)
```c
#ifndef MEMORY_H
#define MEMORY_H

#include <stddef.h>

// 메모리 할당 함수들
void* safe_malloc(size_t size);
void* safe_calloc(size_t count, size_t size);
void* safe_realloc(void* ptr, size_t size);
void safe_free(void* ptr);

// 메모리 풀 관리
typedef struct MemoryPool MemoryPool;

NQueenResult memory_pool_create(MemoryPool** pool, size_t block_size, int initial_blocks);
void memory_pool_destroy(MemoryPool* pool);
void* memory_pool_alloc(MemoryPool* pool);
void memory_pool_free(MemoryPool* pool, void* ptr);

// 메모리 디버깅
void memory_debug_enable(void);
void memory_debug_disable(void);
void memory_debug_print_leaks(void);
size_t memory_debug_get_allocated(void);

#endif
```

### 4.2 Timer Component

#### 4.2.1 헤더 파일 (timer.h)
```c
#ifndef TIMER_H
#define TIMER_H

// 고해상도 타이머
typedef struct Timer Timer;

NQueenResult timer_create(Timer** timer);
void timer_destroy(Timer* timer);

void timer_start(Timer* timer);
void timer_stop(Timer* timer);
void timer_reset(Timer* timer);

double timer_get_elapsed_seconds(const Timer* timer);
long timer_get_elapsed_microseconds(const Timer* timer);

// 타임아웃 관리
typedef struct Timeout Timeout;

NQueenResult timeout_create(Timeout** timeout, double seconds);
void timeout_destroy(Timeout* timeout);
bool timeout_is_expired(const Timeout* timeout);
double timeout_get_remaining(const Timeout* timeout);

#endif
```

### 4.3 Logger Component

#### 4.3.1 헤더 파일 (logger.h)
```c
#ifndef LOGGER_H
#define LOGGER_H

// 로그 레벨
typedef enum {
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO = 1,
    LOG_LEVEL_WARNING = 2,
    LOG_LEVEL_ERROR = 3,
    LOG_LEVEL_FATAL = 4
} LogLevel;

// 로거 설정
typedef struct {
    LogLevel min_level;          // 최소 로그 레벨
    bool console_output;         // 콘솔 출력 여부
    bool file_output;            // 파일 출력 여부
    char* log_file_path;         // 로그 파일 경로
    bool timestamp_enabled;      // 타임스탬프 포함 여부
} LoggerConfig;

// 로거 함수들
NQueenResult logger_init(const LoggerConfig* config);
void logger_cleanup(void);

void logger_log(LogLevel level, const char* format, ...);
void logger_debug(const char* format, ...);
void logger_info(const char* format, ...);
void logger_warning(const char* format, ...);
void logger_error(const char* format, ...);
void logger_fatal(const char* format, ...);

// 로그 레벨 제어
void logger_set_level(LogLevel level);
LogLevel logger_get_level(void);

#endif
```

## 5. Interface Components

### 5.1 CLI Handler Component

#### 5.1.1 헤더 파일 (cli_handler.h)
```c
#ifndef CLI_HANDLER_H
#define CLI_HANDLER_H

// 명령행 옵션
typedef struct {
    int board_size;              // 보드 크기
    bool find_all;               // 모든 해 찾기
    bool verbose;                // 상세 출력
    bool benchmark;              // 벤치마크 모드
    int timeout;                 // 타임아웃 (초)
    char* output_file;           // 출력 파일
    bool help;                   // 도움말 표시
    bool version;                // 버전 정보 표시
} CLIOptions;

// CLI 함수들
NQueenResult cli_parse_arguments(int argc, char* argv[], CLIOptions* options);
void cli_print_help(const char* program_name);
void cli_print_version(void);
void cli_print_usage(const char* program_name);

// 결과 출력
void cli_print_solutions(const SolutionSet* solutions, const CLIOptions* options);
void cli_print_statistics(const Statistics* stats, const CLIOptions* options);
void cli_save_results(const SolutionSet* solutions, const char* filename);

#endif
```

### 5.2 Validator Component

#### 5.2.1 헤더 파일 (validator.h)
```c
#ifndef VALIDATOR_H
#define VALIDATOR_H

// 검증 결과
typedef enum {
    VALIDATION_SUCCESS = 0,
    VALIDATION_ERROR_INVALID_SIZE = -1,
    VALIDATION_ERROR_INVALID_SOLUTION = -2,
    VALIDATION_ERROR_QUEEN_CONFLICT = -3,
    VALIDATION_ERROR_INCOMPLETE = -4
} ValidationResult;

// 입력 검증
ValidationResult validate_board_size(int size);
ValidationResult validate_timeout(int timeout);
ValidationResult validate_cli_options(const CLIOptions* options);

// 해 검증
ValidationResult validate_solution(const int* solution, int size);
ValidationResult validate_solution_set(const SolutionSet* solutions);
ValidationResult validate_queen_placement(const Board* board, int row, int col);

// 오류 메시지
const char* validation_get_error_message(ValidationResult result);
void validation_print_error(ValidationResult result, const char* context);

#endif
```

## 6. 컴포넌트 인터랙션

### 6.1 초기화 시퀀스
```
main()
  → cli_parse_arguments()
  → validate_cli_options()
  → nqueen_solver_create()
    → board_create()
    → stats_create()
    → logger_init()
```

### 6.2 실행 시퀀스
```
nqueen_solver_solve()
  → stats_start_timer()
  → backtrack_solve()
    → board_place_queen()
    → board_is_safe()
    → solution_set_add()
    → stats_increment_nodes()
  → stats_stop_timer()
```

### 6.3 종료 시퀀스
```
main() cleanup
  → nqueen_solver_destroy()
    → board_destroy()
    → stats_destroy()
  → solution_set_destroy()
  → logger_cleanup()
  → memory_debug_print_leaks()
```

## 7. 컴포넌트 테스트 전략

### 7.1 단위 테스트
- 각 컴포넌트별 독립적 테스트
- Mock 객체를 이용한 의존성 격리
- 경계값 및 오류 조건 테스트

### 7.2 통합 테스트
- 컴포넌트 간 인터페이스 테스트
- 데이터 플로우 검증
- 성능 측정

### 7.3 시스템 테스트
- 전체 시스템 기능 검증
- 다양한 입력 조건 테스트
- 장시간 실행 안정성 테스트