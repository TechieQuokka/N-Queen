#ifndef CLI_H
#define CLI_H

#include "common.h"

/* 명령행 옵션 */
typedef struct {
    int board_size;              /* 보드 크기 */
    bool find_all;               /* 모든 해 찾기 */
    bool verbose;                /* 상세 출력 */
    bool show_progress;          /* 진행률 표시 */
    bool help;                   /* 도움말 표시 */
    bool version;                /* 버전 정보 표시 */
    int max_solutions;           /* 최대 해 개수 */
} CLIOptions;

/* CLI 함수들 */
NQueenResult cli_parse_arguments(int argc, char* argv[], CLIOptions* options);
void cli_print_help(const char* program_name);
void cli_print_version(void);
void cli_print_usage(const char* program_name);
NQueenResult cli_validate_options(const CLIOptions* options);

/* ASCII 아트 출력 */
void cli_print_banner(void);

#endif