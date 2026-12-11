// LEGO LOCO.scr: the entry points SCRNSAVE.LIB calls (00401f30-00402078).
#include "locoscr.h"

LRESULT WINAPI ScreenSaverProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    HDC hdc;
    PAINTSTRUCT ps;
    RECT rcUpdate, rcWindow;
    switch (msg) {
    case WM_CREATE:
        OutputDebugStringA("WM_CREATE\n");
        if (!OnCreate(hwnd, msg, wParam, lParam))
            return -1;
        break;
    case WM_PAINT: {
        OutputDebugStringA("WM_PAINT\n");
        if (GetUpdateRect(hwnd, &rcUpdate, FALSE)) {
            hdc = BeginPaint(hwnd, &ps);
            if (!hdc) {
                EndPaint(hwnd, &ps);
                return 1;
            }
        }
        PaintPreview(hdc, hwnd);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_CLOSE:
        OutputDebugStringA("WM_CLOSE\n");
        OnClose(msg, wParam, lParam);
        break;
    case WM_ERASEBKGND: {
        OutputDebugStringA("WM_ERASEBKGND\n");
        GetWindowRect(hwnd, &rcWindow);
        hdc = GetDC(hwnd);
        if (hdc) {
            FillRect(hdc, &rcWindow, (HBRUSH)GetStockObject(BLACK_BRUSH));
            ReleaseDC(hwnd, hdc);
        }
        return 1;
    }
    }
    return DefScreenSaverProc(hwnd, msg, wParam, lParam);
}

BOOL WINAPI ScreenSaverConfigureDialog(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    return ConfigDialog(hDlg, msg, wParam, lParam);
}

BOOL WINAPI RegisterDialogClasses(HANDLE hInst)
{
    return TRUE;
}
