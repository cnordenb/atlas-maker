#include <windows.h>
#include <commctrl.h>

#include "app.h"
#include "image.h"

int gui_run(void)
{
    INITCOMMONCONTROLSEX controls = {sizeof controls, ICC_STANDARD_CLASSES};
    int code = 1;

    InitCommonControlsEx(&controls);
    if (FAILED(CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE))) return 1;
    if (image_startup() == IMAGE_OK) {
        code = window_run(SW_SHOWDEFAULT);
        image_shutdown();
    } else {
        dialog_error(L"Windows Imaging Component is not available.");
    }
    CoUninitialize();
    return code;
}
