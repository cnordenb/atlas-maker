#include <windows.h>

#include "cli/cli.h"
#include "gui/app.h"

static void leave_own_console(void)
{
    DWORD processes[2];

    if (GetConsoleProcessList(processes, 2) == 1) FreeConsole();
}

int wmain(int argc, wchar_t **argv)
{
    if (argc != 1) return cli_run(argc, argv);
    leave_own_console();
    return gui_run();
}
