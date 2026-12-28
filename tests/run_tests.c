#include <stdio.h>
#include <wchar.h>

#include "check.h"

static int run(const Test *tests, int count, int *number)
{
    int failures = 0;

    for (int i = 0; i < count; i++, (*number)++) {
        if (!tests[i]()) {
            fprintf(stderr, "Test %d failed\n", *number);
            failures++;
        }
    }
    return failures;
}

int wmain(int argc, wchar_t **argv)
{
    int number = 1;
    int failures;

    if (argc != 3) {
        fprintf(stderr, "usage: run_tests <project directory> <program>\n");
        return 2;
    }
    failures = run(layout_tests, layout_test_count, &number);
    if (atlas_tests_start(argv[1]) != 0) {
        fprintf(stderr, "could not start Windows Imaging Component\n");
        return 2;
    }
    failures += run(atlas_tests, atlas_test_count, &number);
    atlas_tests_stop();
    cli_tests_start(argv[1], argv[2]);
    failures += run(cli_tests, cli_test_count, &number);
    gui_tests_start(argv[1]);
    failures += run(gui_tests, gui_test_count, &number);
    gui_tests_stop();
    rules_tests_start(argv[1]);
    failures += run(rules_tests, rules_test_count, &number);
    printf("%d of %d tests passed\n", number - 1 - failures, number - 1);
    return failures;
}
