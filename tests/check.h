#ifndef CHECK_H
#define CHECK_H

#include <wchar.h>

typedef int (*Test)(void);

extern const Test layout_tests[];
extern const int layout_test_count;

extern const Test atlas_tests[];
extern const int atlas_test_count;

extern const Test cli_tests[];
extern const int cli_test_count;

extern const Test gui_tests[];
extern const int gui_test_count;

extern const Test rules_tests[];
extern const int rules_test_count;

int atlas_tests_start(const wchar_t *project_dir);
void atlas_tests_stop(void);
void cli_tests_start(const wchar_t *project_dir, const wchar_t *cli_program);
void gui_tests_start(const wchar_t *project_dir);
void gui_tests_stop(void);
void rules_tests_start(const wchar_t *project_dir);

#endif
