// AltKeyTest.cpp
// Author: katahiromz
// License: MIT
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>

BOOL OnInitDialog(HWND hwnd, HWND hwndFocus, LPARAM lParam)
{
    return TRUE;
}

void OnCommand(HWND hwnd, int id, HWND hwndCtl, UINT codeNotify)
{
    switch (id)
    {
    case IDOK:
    case IDCANCEL:
        DestroyWindow(hwnd);
        break;
    case 100:
        MessageBoxA(hwnd, "Success!", "AltKeyTest", MB_ICONINFORMATION);
        break;
    }
}

void OnDestroy(HWND hwnd)
{
    PostQuitMessage(0);
}

INT_PTR CALLBACK
DialogProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
        HANDLE_MSG(hwnd, WM_INITDIALOG, OnInitDialog);
        HANDLE_MSG(hwnd, WM_COMMAND, OnCommand);
        HANDLE_MSG(hwnd, WM_DESTROY, OnDestroy);
    }
    return 0;
}

INT WINAPI
WinMain(HINSTANCE   hInstance,
        HINSTANCE   hPrevInstance,
        LPSTR       lpCmdLine,
        INT         nCmdShow)
{
    InitCommonControls();

    HACCEL hAccel = LoadAccelerators(hInstance, MAKEINTRESOURCE(1));
    if (!hAccel)
    {
        MessageBoxA(NULL, "LoadAccelerators failed.", NULL, MB_ICONERROR);
        return 1;
    }

    HWND hwnd = CreateDialog(hInstance, MAKEINTRESOURCE(1), NULL, DialogProc);
    if (!hwnd)
    {
        MessageBoxA(NULL, "CreateDialog failed.", NULL, MB_ICONERROR);
        DestroyAcceleratorTable(hAccel);
        return 1;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        if (TranslateAccelerator(hwnd, hAccel, &msg))
            continue;
        if (IsDialogMessage(hwnd, &msg))
            continue;
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    DestroyAcceleratorTable(hAccel);
    return (INT)msg.wParam;
}
