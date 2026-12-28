#include <windows.h>
#include <stdio.h>
#include <wchar.h>

#include "app.h"
#include "check.h"

#define PATH_LEN 1024
#define SAID_LEN 4096
#define WAIT_MS 10000
#define POLL_MS 50
#define SAME_SIZE 4
#define IN_DIR L"test_cli_in"
#define EMPTY_DIR L"test_cli_empty"
#define WIDE_DIR L"test_cli_wide"
#define OUT_DIR L"test_cli_out"
#define OUT_FILE OUT_DIR L"\\atlas.webp"
#define NOT_AN_IMAGE IN_DIR L"\\notes.txt"

typedef struct {
    DWORD process;
    HWND window;
} Search;

static const wchar_t *const same_size[SAME_SIZE] = {L"date.png", L"Banana.png", L"apple.png", L"cherry.png"};
static const wchar_t *program;
static wchar_t data_dir[PATH_LEN];
static wchar_t said[SAID_LEN];

static const wchar_t *run_cli(const wchar_t *in_dir)
{
    wchar_t command[PATH_LEN * 3];
    char bytes[SAID_LEN];
    size_t size = 0;
    FILE *pipe;

    swprintf(command, PATH_LEN * 3, L"\"\"%ls\" \"%ls\" \"%ls\" 2>&1\"", program, in_dir, OUT_DIR);
    pipe = _wpopen(command, L"rb");
    if (pipe != NULL) {
        size = fread(bytes, 1, sizeof bytes, pipe);
        _pclose(pipe);
    }
    said[MultiByteToWideChar(CP_UTF8, 0, bytes, (int)size, said, SAID_LEN - 1)] = L'\0';
    return said;
}

static int says(const wchar_t *in_dir, const wchar_t *text)
{
    return wcsstr(run_cli(in_dir), text) != NULL;
}

static int folder_images_are_all_added(void)
{
    return says(IN_DIR, L"Images: 4");
}

static int atlas_is_saved_in_the_output_folder(void)
{
    DeleteFileW(OUT_FILE);
    run_cli(IN_DIR);
    return GetFileAttributesW(OUT_FILE) != INVALID_FILE_ATTRIBUTES;
}

static int grid_is_shown(void)
{
    return says(IN_DIR, L"Grid: 2 x 2");
}

static int tile_size_is_shown(void)
{
    return says(IN_DIR, L"Tile size: 100 x 100 px");
}

static int atlas_size_is_shown(void)
{
    return says(IN_DIR, L"Atlas: 200 x 200 px");
}

static int saved_size_is_shown(void)
{
    return says(IN_DIR, L"Saved 200 x 200 px atlas");
}

static int saved_place_is_shown(void)
{
    wchar_t place[PATH_LEN] = L"no place";

    GetFullPathNameW(OUT_FILE, PATH_LEN, place, NULL);
    return says(IN_DIR, place);
}

static int differing_image_is_shown(void)
{
    return says(data_dir, L"odd_50x50.png");
}

static int folder_without_images_is_refused(void)
{
    return says(EMPTY_DIR, L"No PNG images");
}

static int too_large_atlas_is_refused(void)
{
    return says(WIDE_DIR, L"too large");
}

static BOOL CALLBACK keep_looking(HWND hwnd, LPARAM lparam)
{
    Search *search = (Search *)lparam;
    wchar_t title[PATH_LEN] = L"";
    DWORD process = 0;

    GetWindowThreadProcessId(hwnd, &process);
    GetWindowTextW(hwnd, title, PATH_LEN);
    if (process != search->process || wcscmp(title, APP_TITLE) != 0) return TRUE;
    search->window = hwnd;
    return FALSE;
}

static HWND window_of(DWORD process)
{
    Search search = {process, NULL};

    for (int waited = 0; waited < WAIT_MS; waited += POLL_MS) {
        EnumWindows(keep_looking, (LPARAM)&search);
        if (search.window != NULL) return search.window;
        Sleep(POLL_MS);
    }
    return NULL;
}

static int program_opens_the_window(void)
{
    STARTUPINFOW startup = {0};
    PROCESS_INFORMATION started;
    wchar_t command[PATH_LEN];
    HWND opened;

    startup.cb = sizeof startup;
    startup.dwFlags = STARTF_USESHOWWINDOW;
    startup.wShowWindow = SW_HIDE;
    swprintf(command, PATH_LEN, L"\"%ls\"", program);
    if (!CreateProcessW(NULL, command, NULL, NULL, FALSE, 0, NULL, NULL, &startup, &started)) return 0;
    opened = window_of(started.dwProcessId);
    if (opened != NULL) PostMessageW(opened, WM_CLOSE, 0, 0);
    if (WaitForSingleObject(started.hProcess, WAIT_MS) != WAIT_OBJECT_0) TerminateProcess(started.hProcess, 1);
    CloseHandle(started.hThread);
    CloseHandle(started.hProcess);
    return opened != NULL;
}

static void copy_fixture(const wchar_t *name, const wchar_t *dir)
{
    wchar_t from[PATH_LEN];
    wchar_t to[PATH_LEN];

    swprintf(from, PATH_LEN, L"%ls/%ls", data_dir, name);
    swprintf(to, PATH_LEN, L"%ls/%ls", dir, name);
    CopyFileW(from, to, FALSE);
}

void cli_tests_start(const wchar_t *project_dir, const wchar_t *cli_program)
{
    program = cli_program;
    swprintf(data_dir, PATH_LEN, L"%ls/tests/data", project_dir);
    CreateDirectoryW(IN_DIR, NULL);
    CreateDirectoryW(EMPTY_DIR, NULL);
    CreateDirectoryW(WIDE_DIR, NULL);
    for (int i = 0; i < SAME_SIZE; i++) copy_fixture(same_size[i], IN_DIR);
    CloseHandle(CreateFileW(NOT_AN_IMAGE, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL));
    copy_fixture(L"wide_16384x1.png", WIDE_DIR);
}

const Test cli_tests[] = {
    folder_images_are_all_added,
    atlas_is_saved_in_the_output_folder,
    grid_is_shown,
    tile_size_is_shown,
    atlas_size_is_shown,
    saved_size_is_shown,
    saved_place_is_shown,
    differing_image_is_shown,
    folder_without_images_is_refused,
    too_large_atlas_is_refused,
    program_opens_the_window,
};

const int cli_test_count = (int)(sizeof cli_tests / sizeof cli_tests[0]);
