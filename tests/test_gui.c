#include <windows.h>
#include <stdio.h>
#include <wchar.h>

#include "app.h"
#include "check.h"
#include "image.h"

#define PATH_LEN 1024
#define TEXT_LEN 1024
#define OUT_FILE L"test_gui_out.webp"
#define NO_SUCH_FOLDER_FILE L"test_gui_no_such_folder\\atlas.webp"
#define RESIZE_LABEL L"Resize each image to width:"

enum { FIX_DATE, FIX_BANANA, FIX_APPLE, FIX_CHERRY, FIX_ODD, FIX_WIDE, FIXTURES };
static const wchar_t *const names[FIXTURES] = {
    L"date.png", L"Banana.png", L"apple.png", L"cherry.png", L"odd_50x50.png", L"wide_16384x1.png"
};

static wchar_t data_dir[PATH_LEN];
static int picked_first;
static int picked_count;
static const wchar_t *picked_output;
static wchar_t error_shown[TEXT_LEN];

int dialog_open_images(wchar_t *buffer, DWORD len)
{
    size_t at = (size_t)swprintf(buffer, len, L"%ls", data_dir);

    for (int i = 0; i < picked_count; i++) {
        buffer[at] = picked_count == 1 ? L'\\' : L'\0';
        at += 1 + (size_t)swprintf(buffer + at + 1, len - at - 1, L"%ls", names[picked_first + i]);
    }
    buffer[at + 1] = L'\0';
    return 1;
}

int dialog_save_atlas(wchar_t *path, DWORD len, const wchar_t *dir)
{
    (void)dir;
    swprintf(path, len, L"%ls", picked_output);
    return 1;
}

void dialog_error(const wchar_t *text)
{
    swprintf(error_shown, TEXT_LEN, L"%ls", text);
}

static void open_window(void)
{
    window_close();
    error_shown[0] = L'\0';
    window_open(SW_HIDE);
}

static HWND button(const wchar_t *label)
{
    return FindWindowExW(app.hwnd, NULL, L"BUTTON", label);
}

static void click(const wchar_t *label)
{
    HWND clicked = button(label);

    if (!IsWindowEnabled(clicked)) return;
    SendMessageW(app.hwnd, WM_COMMAND, MAKEWPARAM(GetDlgCtrlID(clicked), BN_CLICKED), (LPARAM)clicked);
}

static void tick(const wchar_t *label)
{
    SendMessageW(button(label), BM_SETCHECK, BST_CHECKED, 0);
    click(label);
}

static void type(HWND field, const wchar_t *text)
{
    if (IsWindowEnabled(field)) SetWindowTextW(field, text);
}

static void left_click(int index)
{
    RECT item = {0, 0, 0, 0};
    LPARAM at;

    if (!IsWindowEnabled(app.list)) return;
    SendMessageW(app.list, LB_GETITEMRECT, (WPARAM)index, (LPARAM)&item);
    at = MAKELPARAM(item.left + 1, item.top + 1);
    SendMessageW(app.list, WM_LBUTTONDOWN, MK_LBUTTON, at);
    SendMessageW(app.list, WM_LBUTTONUP, 0, at);
}

static void add(int first, int count)
{
    picked_first = first;
    picked_count = count;
    click(L"Add PNGs...");
}

static void browse(const wchar_t *file)
{
    picked_output = file;
    click(L"Browse...");
}

static void four_images(void)
{
    open_window();
    add(FIX_DATE, 4);
}

static void resized_to(const wchar_t *width)
{
    four_images();
    tick(RESIZE_LABEL);
    type(app.width, width);
}

static void create_atlas(const wchar_t *file)
{
    four_images();
    browse(file);
    click(L"Create atlas");
}

static int shows(const wchar_t *text)
{
    wchar_t shown[TEXT_LEN];

    for (HWND child = GetWindow(app.hwnd, GW_CHILD); child != NULL; child = GetWindow(child, GW_HWNDNEXT)) {
        GetWindowTextW(child, shown, TEXT_LEN);
        if (wcsstr(shown, text) != NULL) return 1;
    }
    return 0;
}

static int listed(void)
{
    return (int)SendMessageW(app.list, LB_GETCOUNT, 0, 0);
}

static int lists(int index, const wchar_t *name)
{
    wchar_t item[PATH_LEN] = L"";

    SendMessageW(app.list, LB_GETTEXT, (WPARAM)index, (LPARAM)item);
    return wcscmp(item, name) == 0;
}

static int add_button_adds_the_chosen_images(void)
{
    four_images();
    return listed() == 4;
}

static int images_join_a_list_that_holds_images(void)
{
    open_window();
    add(FIX_DATE, 2);
    add(FIX_APPLE, 1);
    return listed() == 3;
}

static int listed_image_is_not_added_again(void)
{
    open_window();
    add(FIX_DATE, 2);
    add(FIX_DATE, 1);
    return listed() == 2;
}

static int list_shows_the_file_name(void)
{
    open_window();
    add(FIX_CHERRY, 1);
    return lists(0, L"cherry.png");
}

static int list_is_kept_in_atlas_order(void)
{
    four_images();
    return lists(0, L"apple.png");
}

static int clicked_image_is_selected(void)
{
    four_images();
    left_click(1);
    return SendMessageW(app.list, LB_GETSEL, 1, 0) > 0;
}

static int remove_button_removes_the_selected_image(void)
{
    four_images();
    left_click(0);
    click(L"Remove");
    return lists(0, L"Banana.png");
}

static int clear_button_empties_the_list(void)
{
    four_images();
    click(L"Clear");
    return listed() == 0;
}

static int differing_image_is_named_in_the_window(void)
{
    open_window();
    add(FIX_CHERRY, 2);
    return shows(L"odd_50x50.png is 50 x 50 px");
}

static int entered_width_is_the_tile_width(void)
{
    resized_to(L"60");
    return shows(L"60 x 60 px tiles");
}

static int width_below_1_is_refused(void)
{
    resized_to(L"0");
    return shows(L"Enter a width from 1 to 16383 px.");
}

static int width_above_16383_is_refused(void)
{
    resized_to(L"16384");
    return shows(L"Enter a width from 1 to 16383 px.");
}

static int too_large_atlas_is_refused_in_the_window(void)
{
    open_window();
    add(FIX_WIDE, 1);
    return shows(L"Too large");
}

static int chosen_output_file_is_shown(void)
{
    open_window();
    browse(OUT_FILE);
    return shows(OUT_FILE);
}

static int grid_is_shown_in_the_window(void)
{
    four_images();
    return shows(L"2 x 2 grid");
}

static int tile_size_is_shown_in_the_window(void)
{
    four_images();
    return shows(L"100 x 100 px tiles");
}

static int atlas_size_is_shown_in_the_window(void)
{
    four_images();
    return shows(L"= 200 x 200 px");
}

static int empty_list_keeps_create_unusable(void)
{
    open_window();
    browse(OUT_FILE);
    return !IsWindowEnabled(button(L"Create atlas"));
}

static int missing_output_file_keeps_create_unusable(void)
{
    four_images();
    return !IsWindowEnabled(button(L"Create atlas"));
}

static int create_button_saves_the_atlas(void)
{
    DeleteFileW(OUT_FILE);
    create_atlas(OUT_FILE);
    return GetFileAttributesW(OUT_FILE) != INVALID_FILE_ATTRIBUTES;
}

static int saved_size_is_shown_in_the_window(void)
{
    create_atlas(OUT_FILE);
    return shows(L"Saved 200 x 200 px atlas");
}

static int saved_place_is_shown_in_the_window(void)
{
    create_atlas(OUT_FILE);
    return shows(L"atlas to " OUT_FILE);
}

static int failure_is_explained_in_the_window(void)
{
    create_atlas(NO_SUCH_FOLDER_FILE);
    return wcsstr(error_shown, L"Could not write " NO_SUCH_FOLDER_FILE) != NULL;
}

void gui_tests_start(const wchar_t *project_dir)
{
    wchar_t relative[PATH_LEN];

    swprintf(relative, PATH_LEN, L"%ls/tests/data", project_dir);
    GetFullPathNameW(relative, PATH_LEN, data_dir, NULL);
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    image_startup();
}

void gui_tests_stop(void)
{
    window_close();
    image_shutdown();
    CoUninitialize();
}

const Test gui_tests[] = {
    add_button_adds_the_chosen_images,
    images_join_a_list_that_holds_images,
    listed_image_is_not_added_again,
    list_shows_the_file_name,
    list_is_kept_in_atlas_order,
    clicked_image_is_selected,
    remove_button_removes_the_selected_image,
    clear_button_empties_the_list,
    differing_image_is_named_in_the_window,
    entered_width_is_the_tile_width,
    width_below_1_is_refused,
    width_above_16383_is_refused,
    too_large_atlas_is_refused_in_the_window,
    chosen_output_file_is_shown,
    grid_is_shown_in_the_window,
    tile_size_is_shown_in_the_window,
    atlas_size_is_shown_in_the_window,
    empty_list_keeps_create_unusable,
    missing_output_file_keeps_create_unusable,
    create_button_saves_the_atlas,
    saved_size_is_shown_in_the_window,
    saved_place_is_shown_in_the_window,
    failure_is_explained_in_the_window,
};

const int gui_test_count = (int)(sizeof gui_tests / sizeof gui_tests[0]);
