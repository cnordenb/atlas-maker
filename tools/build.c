#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "../src/cli/cli.h"

#define COMMAND_LEN 4096
#define FLAGS_LEN 512
#define PATH_LEN 260
#define PATH_WORD "%259s"
#define WEBP_VERSION "1.6.0"
#define WEBP "build/libwebp-" WEBP_VERSION
#define WEBP_LIB WEBP ".a"
#define WEBP_ARCHIVE WEBP ".tar.gz"
#define WEBP_URL "https://github.com/webmproject/libwebp/archive/refs/tags/v" WEBP_VERSION ".tar.gz"
#define MAKE_LIBWEBP \
    "echo Downloading libwebp " WEBP_VERSION " && curl -L -f -s -S -o " WEBP_ARCHIVE " " WEBP_URL \
    " && tar -xf " WEBP_ARCHIVE " -C build && echo Compiling libwebp && cd build\\libwebp-" WEBP_VERSION \
    " && gcc -O2 -DNDEBUG -I. -c src/dec/*.c src/dsp/*.c src/enc/*.c src/utils/*.c sharpyuv/*.c" \
    " && cd ..\\.. && ar rcs " WEBP_LIB " " WEBP "/*.o"
#define GCC \
    "gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0A00 " \
    "-DWINVER=0x0A00 -Isrc/core -Isrc/gui -Ires -I" WEBP "/src -municode -static"
#define LIBS " " WEBP_LIB " -lwindowscodecs -lole32 -luuid -lgdi32 -lcomctl32 -lcomdlg32"
#define MAKE_RESOURCE "windres -Ires res/app.rc -O coff -o build/app.res"
#define RUN_TESTS "echo Running the tests && cd build && .\\run_tests.exe .. .\\" CLI_NAME ".exe"

typedef struct {
    const char *file;
    const char *sources;
    const char *more;
} Program;

typedef struct {
    char gcc[COMMAND_LEN];
    char folder[PATH_LEN];
    char objects[COMMAND_LEN];
    int ok;
} Work;

static const Program programs[] = {
    {"build/" CLI_NAME ".exe", "src/*.c src/gui/*.c src/cli/*.c src/core/*.c", " build/app.res"},
    {"build/run_tests.exe", "tests/*.c src/gui/window.c src/gui/actions.c src/core/*.c", ""},
};

static int run(const char *command)
{
    fflush(stdout);
    return system(command) == 0;
}

static int in_project(void)
{
    if (_access("tools/build.c", 0) == 0) return 1;
    puts("Run build.exe in the project's folder.");
    return 0;
}

static int libwebp_is_made(void)
{
    _mkdir("build");
    return _access(WEBP_LIB, 0) == 0 || run(MAKE_LIBWEBP);
}

static time_t changed(const char *path)
{
    struct _stat info;

    return _stat(path, &info) == 0 ? info.st_mtime : 0;
}

static int newer_than(FILE *list, time_t made)
{
    char path[PATH_LEN];
    int newer = 0;

    while (fscanf(list, PATH_WORD, path) == 1) newer |= changed(path) >= made;
    return newer;
}

static int stale(const char *object)
{
    char deps[PATH_LEN];
    FILE *list;
    int old;

    snprintf(deps, sizeof deps, "%s", object);
    deps[strlen(deps) - 1] = 'd';
    list = fopen(deps, "r");
    if (list == NULL) return 1;
    old = newer_than(list, changed(object));
    fclose(list);
    return old;
}

static int compiled(const Work *work, const char *source, const char *object)
{
    char command[COMMAND_LEN * 2];

    if (!stale(object)) return 1;
    printf("Compiling %s\n", source);
    snprintf(command, sizeof command, "%s -MMD -c -o %s %s", work->gcc, object, source);
    return run(command);
}

static void add_source(Work *work, const char *source)
{
    char object[PATH_LEN * 2];
    size_t used = strlen(work->objects);

    snprintf(object, sizeof object, "%s/%s", work->folder, strrchr(source, '/') + 1);
    object[strlen(object) - 1] = 'o';
    work->ok = work->ok && compiled(work, source, object);
    snprintf(work->objects + used, sizeof work->objects - used, " %s", object);
}

static void add_matches(Work *work, const char *pattern, intptr_t search, struct _finddata_t *found)
{
    char source[PATH_LEN * 2];
    int folder = (int)(strrchr(pattern, '/') - pattern) + 1;

    do {
        snprintf(source, sizeof source, "%.*s%s", folder, pattern, found->name);
        add_source(work, source);
    } while (_findnext(search, found) == 0);
    _findclose(search);
}

static void add_pattern(Work *work, const char *pattern)
{
    struct _finddata_t found;
    intptr_t search = _findfirst(pattern, &found);

    if (search != -1) {
        add_matches(work, pattern, search, &found);
        return;
    }
    printf("No file matches %s\n", pattern);
    work->ok = 0;
}

static void add_sources(Work *work, const char *patterns)
{
    char pattern[PATH_LEN];
    int used = 0;

    work->objects[0] = '\0';
    for (; sscanf(patterns, PATH_WORD "%n", pattern, &used) == 1; patterns += used) add_pattern(work, pattern);
}

static int linked(const Work *work, const Program *program)
{
    char command[COMMAND_LEN * 3];

    snprintf(command, sizeof command, "%s -o %s%s%s" LIBS, work->gcc, program->file, work->objects, program->more);
    return run(command);
}

static void make_program(Work *work, const Program *program)
{
    add_sources(work, program->sources);
    work->ok = work->ok && linked(work, program);
}

static unsigned hash(const char *text)
{
    unsigned value = 2166136261u;

    for (; *text != '\0'; text++) value = (value ^ (unsigned char)*text) * 16777619u;
    return value;
}

static int programs_are_made(const char *flags)
{
    static Work work;

    snprintf(work.gcc, sizeof work.gcc, GCC "%s", flags);
    snprintf(work.folder, sizeof work.folder, "build/obj-%08x", hash(work.gcc));
    _mkdir(work.folder);
    work.ok = run(MAKE_RESOURCE);
    for (size_t i = 0; i < sizeof programs / sizeof programs[0]; i++) make_program(&work, &programs[i]);
    return work.ok;
}

static int build(const char *flags)
{
    return libwebp_is_made() && programs_are_made(flags);
}

static int test(int built)
{
    return built && run(RUN_TESTS);
}

static void join(char *flags, char **words)
{
    flags[0] = '\0';
    for (; *words != NULL; words++) {
        snprintf(flags + strlen(flags), FLAGS_LEN - strlen(flags), " %s", *words);
    }
}

static int report(int built, int tested)
{
    static const char *const verdicts[] = {"Build failed.", "Tests failed.", "Build and tests passed."};

    puts(verdicts[built + tested]);
    return !tested;
}

int main(int argc, char **argv)
{
    char flags[FLAGS_LEN];
    int built;

    (void)argc;
    join(flags, argv + 1);
    built = in_project() && build(flags);
    return report(built, test(built));
}
