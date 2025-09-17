# N-Queen 구현 가이드 및 테스트 전략

## 1. 개발 환경 설정

### 1.1 필수 도구
- **컴파일러**: GCC 7.0+ 또는 Clang 6.0+
- **빌드 시스템**: Make 또는 CMake
- **디버거**: GDB 또는 LLDB
- **메모리 검사**: Valgrind (Linux/macOS)
- **정적 분석**: Cppcheck, Clang Static Analyzer

### 1.2 프로젝트 구조
```
N-Queen/
├── src/                    # 소스 코드
│   ├── core/              # 핵심 모듈
│   ├── utils/             # 유틸리티 모듈
│   └── main.c             # 메인 프로그램
├── include/               # 헤더 파일
├── tests/                 # 테스트 코드
├── docs/                  # 문서
├── build/                 # 빌드 출력
├── scripts/               # 빌드/테스트 스크립트
├── Makefile              # 빌드 설정
└── README.md             # 프로젝트 설명
```

### 1.3 빌드 시스템 설정

#### 1.3.1 Makefile 예시
```makefile
# 컴파일러 설정
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2 -g
INCLUDES = -Iinclude
SRCDIR = src
OBJDIR = build/obj
BINDIR = build/bin

# 소스 파일 자동 탐지
SOURCES = $(wildcard $(SRCDIR)/**/*.c $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# 기본 타겟
all: directories $(BINDIR)/nqueen

# 디렉토리 생성
directories:
	@mkdir -p $(OBJDIR) $(BINDIR)

# 실행 파일 빌드
$(BINDIR)/nqueen: $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

# 객체 파일 빌드
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# 테스트 빌드
test: directories test_all

test_all: $(BINDIR)/test_runner
	./$(BINDIR)/test_runner

$(BINDIR)/test_runner: $(filter-out $(OBJDIR)/main.o, $(OBJECTS)) $(wildcard tests/*.c)
	$(CC) $(CFLAGS) $(INCLUDES) $(filter-out $(OBJDIR)/main.o, $(OBJECTS)) tests/*.c -o $@

# 정리
clean:
	rm -rf build/

# 정적 분석
analyze:
	cppcheck --enable=all --inconclusive --std=c99 $(SRCDIR)

# 메모리 검사
memcheck: $(BINDIR)/nqueen
	valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all ./$(BINDIR)/nqueen 8

.PHONY: all directories test test_all clean analyze memcheck
```

## 2. 코딩 표준 및 가이드라인

### 2.1 명명 규칙
- **함수**: snake_case (예: `board_create`, `nqueen_solve`)
- **변수**: snake_case (예: `board_size`, `solution_count`)
- **상수**: UPPER_SNAKE_CASE (예: `MAX_BOARD_SIZE`)
- **타입**: PascalCase (예: `Board`, `SolutionSet`)
- **매크로**: UPPER_SNAKE_CASE (예: `NQUEEN_SUCCESS`)

### 2.2 함수 설계 원칙
```c
// 좋은 예: 명확한 입력/출력, 오류 처리
NQueenResult board_create(Board** board, int size) {
    if (!board || size < 1 || size > MAX_BOARD_SIZE) {
        return NQUEEN_ERROR_INVALID_INPUT;
    }

    *board = safe_malloc(sizeof(Board));
    if (!*board) {
        return NQUEEN_ERROR_MEMORY;
    }

    (*board)->size = size;
    (*board)->queen_positions = safe_calloc(size, sizeof(int));
    if (!(*board)->queen_positions) {
        safe_free(*board);
        *board = NULL;
        return NQUEEN_ERROR_MEMORY;
    }

    return NQUEEN_SUCCESS;
}

// 나쁜 예: 오류 처리 없음, 부작용 있음
Board* create_board(int size) {
    Board* board = malloc(sizeof(Board));
    board->size = size;
    board->queen_positions = malloc(size * sizeof(int));
    return board;
}
```

### 2.3 오류 처리 패턴
```c
// 표준 오류 코드
typedef enum {
    NQUEEN_SUCCESS = 0,
    NQUEEN_ERROR_INVALID_INPUT = -1,
    NQUEEN_ERROR_MEMORY = -2,
    NQUEEN_ERROR_TIMEOUT = -3,
    NQUEEN_ERROR_CANCELLED = -4,
    NQUEEN_ERROR_IO = -5
} NQueenResult;

// 오류 처리 매크로
#define CHECK_RESULT(result) \
    do { \
        NQueenResult _res = (result); \
        if (_res != NQUEEN_SUCCESS) { \
            logger_error("Operation failed: %s", nqueen_strerror(_res)); \
            return _res; \
        } \
    } while(0)

// 사용 예시
NQueenResult solve_nqueen(int size, SolutionSet** solutions) {
    Board* board;
    CHECK_RESULT(board_create(&board, size));

    Statistics* stats;
    CHECK_RESULT(stats_create(&stats));

    // ... 작업 수행

    board_destroy(board);
    stats_destroy(stats);
    return NQUEEN_SUCCESS;
}
```

### 2.4 메모리 관리 패턴
```c
// RAII 스타일 메모리 관리
typedef struct {
    void* ptr;
    void (*destructor)(void*);
} AutoPtr;

#define AUTO_PTR(type, var, init_func, destroy_func) \
    type* var = NULL; \
    CHECK_RESULT(init_func(&var)); \
    AutoPtr auto_##var = {var, (void(*)(void*))destroy_func}; \
    defer(cleanup_auto_ptr, &auto_##var)

// defer 매크로 (컴파일러 확장 필요)
#define defer(func, arg) \
    __attribute__((cleanup(func))) void* _defer_##__LINE__ = (arg)
```

## 3. 단계별 구현 가이드

### 3.1 Phase 1: 기본 데이터 구조

#### 3.1.1 Board 모듈 구현
```c
// include/board.h
#ifndef BOARD_H
#define BOARD_H

#include "common.h"

typedef struct {
    int size;
    int* queen_positions;    // -1: 퀸 없음, 0~size-1: 퀸 위치
    bool* col_attacked;
    bool* diag1_attacked;
    bool* diag2_attacked;
    int queens_placed;
} Board;

NQueenResult board_create(Board** board, int size);
void board_destroy(Board* board);
NQueenResult board_place_queen(Board* board, int row, int col);
NQueenResult board_remove_queen(Board* board, int row, int col);
bool board_is_safe(const Board* board, int row, int col);
void board_print(const Board* board);

#endif
```

#### 3.1.2 구현 팁
- 디버그 모드에서 추가 검증 코드 포함
- 어서션을 활용한 전제 조건 확인
- 명확한 문서화 주석 작성

### 3.2 Phase 2: 백트래킹 알고리즘

#### 3.2.1 기본 백트래킹 구현
```c
// src/backtrack.c
static NQueenResult backtrack_recursive(Board* board, int row,
                                       SolutionSet* solutions,
                                       Statistics* stats) {
    stats_increment_nodes(stats);

    if (row == board->size) {
        int solution[MAX_BOARD_SIZE];
        board_get_solution(board, solution);
        return solution_set_add(solutions, solution, board->size);
    }

    for (int col = 0; col < board->size; col++) {
        if (board_is_safe(board, row, col)) {
            CHECK_RESULT(board_place_queen(board, row, col));

            NQueenResult result = backtrack_recursive(board, row + 1, solutions, stats);
            if (result != NQUEEN_SUCCESS && result != NQUEEN_CONTINUE) {
                board_remove_queen(board, row, col);
                return result;
            }

            board_remove_queen(board, row, col);
        }
    }

    stats_increment_backtracks(stats);
    return NQUEEN_CONTINUE;
}
```

### 3.3 Phase 3: 최적화 구현

#### 3.3.1 비트마스크 최적화
```c
// 비트마스크 기반 빠른 안전성 검사
typedef struct {
    uint32_t cols;
    uint32_t diag1;
    uint32_t diag2;
} BitMask;

static inline bool is_safe_bitmask(const BitMask* mask, int row, int col, int size) {
    return !(mask->cols & (1U << col)) &&
           !(mask->diag1 & (1U << (row + col))) &&
           !(mask->diag2 & (1U << (row - col + size - 1)));
}

static inline void place_queen_bitmask(BitMask* mask, int row, int col, int size) {
    mask->cols |= (1U << col);
    mask->diag1 |= (1U << (row + col));
    mask->diag2 |= (1U << (row - col + size - 1));
}
```

### 3.4 Phase 4: 사용자 인터페이스

#### 3.4.1 CLI 구현
```c
// src/cli_handler.c
int main(int argc, char* argv[]) {
    CLIOptions options = {0};

    if (cli_parse_arguments(argc, argv, &options) != NQUEEN_SUCCESS) {
        cli_print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    if (options.help) {
        cli_print_help(argv[0]);
        return EXIT_SUCCESS;
    }

    // 입력 검증
    if (validate_cli_options(&options) != VALIDATION_SUCCESS) {
        fprintf(stderr, "Invalid options\n");
        return EXIT_FAILURE;
    }

    // 솔버 설정 및 실행
    SolverConfig config = {
        .board_size = options.board_size,
        .find_all_solutions = options.find_all,
        .timeout_seconds = options.timeout
    };

    NQueenSolver* solver;
    CHECK_RESULT(nqueen_solver_create(&solver, &config));

    SolutionSet* solutions;
    NQueenResult result = nqueen_solver_solve(solver, &solutions);

    if (result == NQUEEN_SUCCESS) {
        cli_print_solutions(solutions, &options);
        cli_print_statistics(nqueen_solver_get_stats(solver), &options);
    }

    solution_set_destroy(solutions);
    nqueen_solver_destroy(solver);

    return result == NQUEEN_SUCCESS ? EXIT_SUCCESS : EXIT_FAILURE;
}
```

## 4. 테스트 전략

### 4.1 테스트 분류

#### 4.1.1 단위 테스트
- **범위**: 개별 함수 및 모듈
- **도구**: 커스텀 테스트 프레임워크 또는 CUnit
- **커버리지**: 라인 커버리지 90% 이상

#### 4.1.2 통합 테스트
- **범위**: 모듈 간 상호작용
- **초점**: 데이터 플로우 및 인터페이스

#### 4.1.3 시스템 테스트
- **범위**: 전체 시스템 기능
- **초점**: 실제 사용 시나리오

### 4.2 테스트 프레임워크

#### 4.2.1 간단한 테스트 프레임워크 구현
```c
// tests/test_framework.h
#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int total_tests;
    int passed_tests;
    int failed_tests;
} TestResults;

extern TestResults g_test_results;

#define TEST_ASSERT(condition, message) \
    do { \
        g_test_results.total_tests++; \
        if (condition) { \
            g_test_results.passed_tests++; \
            printf("✓ %s\n", message); \
        } else { \
            g_test_results.failed_tests++; \
            printf("✗ %s (line %d)\n", message, __LINE__); \
        } \
    } while(0)

#define TEST_ASSERT_EQUAL(expected, actual, message) \
    TEST_ASSERT((expected) == (actual), message)

#define TEST_ASSERT_NOT_NULL(ptr, message) \
    TEST_ASSERT((ptr) != NULL, message)

#define RUN_TEST(test_function) \
    do { \
        printf("Running %s...\n", #test_function); \
        test_function(); \
        printf("\n"); \
    } while(0)

void test_print_summary(void);

#endif
```

#### 4.2.2 보드 모듈 테스트 예시
```c
// tests/test_board.c
#include "test_framework.h"
#include "board.h"

void test_board_creation() {
    Board* board;
    NQueenResult result = board_create(&board, 8);

    TEST_ASSERT_EQUAL(NQUEEN_SUCCESS, result, "Board creation should succeed");
    TEST_ASSERT_NOT_NULL(board, "Board should not be null");
    TEST_ASSERT_EQUAL(8, board->size, "Board size should be 8");
    TEST_ASSERT_EQUAL(0, board->queens_placed, "Initially no queens placed");

    board_destroy(board);
}

void test_queen_placement() {
    Board* board;
    board_create(&board, 4);

    NQueenResult result = board_place_queen(board, 0, 1);
    TEST_ASSERT_EQUAL(NQUEEN_SUCCESS, result, "Queen placement should succeed");
    TEST_ASSERT_EQUAL(1, board->queens_placed, "One queen should be placed");
    TEST_ASSERT_EQUAL(1, board->queen_positions[0], "Queen should be at column 1");

    // 같은 열에 배치 시도 (실패해야 함)
    bool safe = board_is_safe(board, 1, 1);
    TEST_ASSERT(!safe, "Same column should not be safe");

    board_destroy(board);
}

void test_safety_check() {
    Board* board;
    board_create(&board, 4);

    board_place_queen(board, 0, 1);

    // 공격 가능한 위치들
    TEST_ASSERT(!board_is_safe(board, 1, 1), "Same column not safe");
    TEST_ASSERT(!board_is_safe(board, 1, 0), "Diagonal not safe");
    TEST_ASSERT(!board_is_safe(board, 1, 2), "Diagonal not safe");

    // 안전한 위치
    TEST_ASSERT(board_is_safe(board, 1, 3), "Position (1,3) should be safe");

    board_destroy(board);
}

void run_board_tests() {
    RUN_TEST(test_board_creation);
    RUN_TEST(test_queen_placement);
    RUN_TEST(test_safety_check);
}
```

### 4.3 벤치마크 테스트

#### 4.3.1 성능 측정 코드
```c
// tests/benchmark.c
#include "timer.h"
#include "nqueen_solver.h"

typedef struct {
    int board_size;
    int expected_solutions;
    double max_time_seconds;
} BenchmarkCase;

static BenchmarkCase benchmark_cases[] = {
    {4, 2, 0.001},
    {8, 92, 0.1},
    {10, 724, 1.0},
    {12, 14200, 10.0}
};

void run_benchmark() {
    printf("Running performance benchmarks...\n");
    printf("Size | Solutions | Time (s) | Nodes/sec\n");
    printf("-----|-----------|----------|----------\n");

    for (int i = 0; i < sizeof(benchmark_cases) / sizeof(benchmark_cases[0]); i++) {
        BenchmarkCase* test_case = &benchmark_cases[i];

        SolverConfig config = {
            .board_size = test_case->board_size,
            .find_all_solutions = true,
            .timeout_seconds = (int)test_case->max_time_seconds + 1
        };

        NQueenSolver* solver;
        nqueen_solver_create(&solver, &config);

        Timer* timer;
        timer_create(&timer);

        timer_start(timer);
        SolutionSet* solutions;
        NQueenResult result = nqueen_solver_solve(solver, &solutions);
        timer_stop(timer);

        double elapsed = timer_get_elapsed_seconds(timer);
        Statistics* stats = nqueen_solver_get_stats(solver);

        printf("%4d | %9d | %8.3f | %8.0f\n",
               test_case->board_size,
               solution_set_count(solutions),
               elapsed,
               stats->nodes_visited / elapsed);

        // 정확성 검증
        TEST_ASSERT_EQUAL(test_case->expected_solutions,
                         solution_set_count(solutions),
                         "Solution count should match expected");

        TEST_ASSERT(elapsed <= test_case->max_time_seconds,
                   "Should complete within time limit");

        solution_set_destroy(solutions);
        nqueen_solver_destroy(solver);
        timer_destroy(timer);
    }
}
```

### 4.4 메모리 테스트

#### 4.4.1 메모리 누수 검사
```bash
#!/bin/bash
# scripts/test_memory.sh

echo "Running memory leak tests..."

# Valgrind 메모리 검사
valgrind --tool=memcheck \
         --leak-check=full \
         --show-leak-kinds=all \
         --track-origins=yes \
         --verbose \
         --log-file=memory_report.txt \
         ./build/bin/nqueen 8

# 메모리 사용량 프로파일링
valgrind --tool=massif \
         --pages-as-heap=yes \
         --massif-out-file=massif.out \
         ./build/bin/nqueen 10

# 결과 분석
if grep -q "no leaks are possible" memory_report.txt; then
    echo "✓ No memory leaks detected"
else
    echo "✗ Memory leaks found:"
    grep "definitely lost\|indirectly lost\|possibly lost" memory_report.txt
fi
```

### 4.5 스트레스 테스트

#### 4.5.1 장시간 실행 테스트
```c
// tests/stress_test.c
void stress_test_long_running() {
    printf("Running long-duration stress test...\n");

    for (int iteration = 0; iteration < 1000; iteration++) {
        for (int size = 4; size <= 12; size++) {
            SolverConfig config = {
                .board_size = size,
                .find_all_solutions = true,
                .timeout_seconds = 30
            };

            NQueenSolver* solver;
            nqueen_solver_create(&solver, &config);

            SolutionSet* solutions;
            NQueenResult result = nqueen_solver_solve(solver, &solutions);

            TEST_ASSERT_EQUAL(NQUEEN_SUCCESS, result, "Solver should not fail");

            solution_set_destroy(solutions);
            nqueen_solver_destroy(solver);

            if (iteration % 100 == 0) {
                printf("Completed %d iterations\n", iteration);
            }
        }
    }

    printf("Stress test completed successfully\n");
}
```

## 5. 배포 및 패키징

### 5.1 릴리스 빌드
```makefile
# 릴리스 빌드 설정
release: CFLAGS = -std=c99 -O3 -DNDEBUG -Wall -Wextra
release: clean directories $(BINDIR)/nqueen

# 정적 링크 빌드 (배포용)
static: CFLAGS += -static
static: release

# 디버그 빌드
debug: CFLAGS = -std=c99 -O0 -g -DDEBUG -Wall -Wextra -fsanitize=address
debug: clean directories $(BINDIR)/nqueen_debug
```

### 5.2 설치 스크립트
```bash
#!/bin/bash
# scripts/install.sh

PREFIX=${PREFIX:-/usr/local}
BINDIR=$PREFIX/bin
MANDIR=$PREFIX/share/man/man1

echo "Installing N-Queen solver to $PREFIX"

# 실행 파일 설치
install -m 755 build/bin/nqueen $BINDIR/

# 매뉴얼 페이지 설치 (선택적)
if [ -f docs/nqueen.1 ]; then
    install -m 644 docs/nqueen.1 $MANDIR/
fi

echo "Installation complete"
echo "Run 'nqueen --help' for usage information"
```

## 6. 지속적 통합 (CI)

### 6.1 GitHub Actions 설정
```yaml
# .github/workflows/ci.yml
name: CI

on: [push, pull_request]

jobs:
  test:
    runs-on: ubuntu-latest

    steps:
    - uses: actions/checkout@v2

    - name: Install dependencies
      run: |
        sudo apt-get update
        sudo apt-get install -y gcc make valgrind cppcheck

    - name: Build
      run: make all

    - name: Run tests
      run: make test

    - name: Run static analysis
      run: make analyze

    - name: Run memory check
      run: make memcheck

    - name: Upload test results
      uses: actions/upload-artifact@v2
      with:
        name: test-results
        path: build/test-results/
```

이렇게 구성된 구현 가이드와 테스트 전략을 통해 신뢰성 있고 효율적인 N-Queen 솔버를 개발할 수 있습니다.