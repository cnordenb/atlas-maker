#include <windows.h>
#include <commdlg.h>

#include "app.h"

void dialog_error(const wchar_t *text)
{
    MessageBoxW(app.hwnd, text, APP_TITLE, MB_ICONERROR | MB_OK);
}

static int too_many(void)
{
    if (CommDlgExtendedError() == FNERR_BUFFERTOOSMALL) {
        dialog_error(L"Too many files were selected at once. Add them in smaller batches.");
    }
    return 0;
}

int dialog_open_images(wchar_t *buffer, DWORD len)
{
    OPENFILENAMEW ofn = {0};

    ofn.lStructSize = sizeof ofn;
    ofn.hwndOwner = app.hwnd;
    ofn.lpstrFilter = L"PNG images (*.png)\0*.png\0";
    ofn.lpstrFile = buffer;
    ofn.nMaxFile = len;
    ofn.lpstrTitle = L"Add PNG images";
    ofn.Flags = OFN_EXPLORER | OFN_ALLOWMULTISELECT | OFN_FILEMUSTEXIST | OFN_HIDEREADONLY;
    if (GetOpenFileNameW(&ofn)) return 1;
    return too_many();
}

int dialog_save_atlas(wchar_t *path, DWORD len, const wchar_t *dir)
{
    OPENFILENAMEW ofn = {0};

    ofn.lStructSize = sizeof ofn;
    ofn.hwndOwner = app.hwnd;
    ofn.lpstrFilter = L"WebP images (*.webp)\0*.webp\0";
    ofn.lpstrFile = path;
    ofn.nMaxFile = len;
    ofn.lpstrInitialDir = dir[0] != L'\0' ? dir : NULL;
    ofn.lpstrDefExt = L"webp";
    ofn.lpstrTitle = L"Save atlas as";
    ofn.Flags = OFN_EXPLORER | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | OFN_NOREADONLYRETURN;
    return GetSaveFileNameW(&ofn) != 0;
}
