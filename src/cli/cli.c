#include <windows.h>
#include <shlobj.h>
#include <fcntl.h>
#include <io.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#include "atlas.h"
#include "cli.h"
#include "image.h"

#define USAGE L"usage: " CLI_NAME L" [input_directory] [output_directory]\n" \
              L"Makes one atlas of the PNG images in input_directory and saves it as " ATLAS_FILE_NAME \
              L" in output_directory."

typedef struct {
    const wchar_t **paths;
    int count;
} Images;

static int fail(const wchar_t *format, ...)
{
    va_list args;

    va_start(args, format);
    vfwprintf(stderr, format, args);
    va_end(args);
    fputwc(L'\n', stderr);
    return 1;
}

static void *must(void *memory)
{
    if (memory == NULL) exit(fail(L"Not enough memory."));
    return memory;
}

static int is_png(const WIN32_FIND_DATAW *entry)
{
    const wchar_t *ending = wcsrchr(entry->cFileName, L'.');

    if (entry->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) return 0;
    return ending != NULL && CompareStringOrdinal(ending, -1, L".png", -1, TRUE) == CSTR_EQUAL;
}

static void find_images(const wchar_t *dir, Images *images)
{
    WIN32_FIND_DATAW entry;
    HANDLE search = FindFirstFileW(must(atlas_file_path(dir, L"*")), &entry);

    if (search == INVALID_HANDLE_VALUE) return;
    do {
        if (!is_png(&entry)) continue;
        images->paths = must(realloc(images->paths, (size_t)(images->count + 1) * sizeof *images->paths));
        images->paths[images->count++] = must(atlas_file_path(dir, entry.cFileName));
    } while (FindNextFileW(search, &entry));
    FindClose(search);
    atlas_sort(images->paths, images->count);
}

static int plan(const Images *images, const wchar_t *in_dir, Layout *layout)
{
    wchar_t err[ATLAS_ERR_LEN] = L"";
    int width;
    int height;

    if (images->count == 0) return fail(L"No PNG images were found in %ls.", in_dir);
    if (atlas_inspect(images->paths, images->count, &width, &height, err, ATLAS_ERR_LEN) != 0) return fail(L"%ls", err);
    if (layout_compute(images->count, width, height, layout) != 0) {
        return fail(L"The atlas would be too large: WebP allows at most %d x %d px.", LAYOUT_MAX_DIM, LAYOUT_MAX_DIM);
    }
    wprintf(L"Images: %d\nGrid: %d x %d\nTile size: %d x %d px\nAtlas: %d x %d px\n", images->count, layout->cols,
            layout->rows, layout->tile_w, layout->tile_h, layout->width, layout->height);
    fflush(stdout);
    return 0;
}

static int save(const Images *images, const Layout *layout, const wchar_t *out_dir)
{
    wchar_t err[ATLAS_ERR_LEN] = L"";
    const wchar_t *out_path = must(atlas_file_path(out_dir, ATLAS_FILE_NAME));
    AtlasRequest req = {images->paths, images->count, layout->tile_w, layout->tile_h, out_path};

    SHCreateDirectoryExW(NULL, out_dir, NULL);
    if (atlas_build(&req, err, ATLAS_ERR_LEN) != 0) return fail(L"%ls", err);
    wprintf(L"Saved %d x %d px atlas to %ls\n", layout->width, layout->height, out_path);
    return 0;
}

static int make_atlas(const wchar_t *in_dir, const wchar_t *out_dir)
{
    Images images = {NULL, 0};
    Layout layout;
    int code;

    find_images(in_dir, &images);
    code = plan(&images, in_dir, &layout);
    return code == 0 ? save(&images, &layout, out_dir) : code;
}

static int run(const wchar_t *in_dir, const wchar_t *out_dir)
{
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    int code;

    if (image_startup() == IMAGE_OK) {
        code = make_atlas(in_dir, out_dir);
        image_shutdown();
    } else {
        code = fail(L"Windows Imaging Component is not available.");
    }
    if (SUCCEEDED(com)) CoUninitialize();
    return code;
}

int cli_run(int argc, wchar_t **argv)
{
    _setmode(_fileno(stdout), _O_U8TEXT);
    _setmode(_fileno(stderr), _O_U8TEXT);
    if (argc != 3) return fail(USAGE);
    return run(must(_wfullpath(NULL, argv[1], 0)), must(_wfullpath(NULL, argv[2], 0)));
}
