// LEGO LOCO.scr: the window, the preview, the settings dialog, the folder and the language (004010cd-00401f30).
// The names were chosen for this decomp (the file has no symbols); the order of the functions is the original's. The screensaver
// framework (WinMain, DefScreenSaverProc, the password code) is SCRNSAVE.LIB's scrnsave.obj.
#include "locoscr.h"

// The compiler orders uninitialized variables by a hash of their names: these names give the original's order.
BITMAP g_bitmapGrey;  // 0040d810
BITMAP g_bitmapReleased;  // 0040d828
BITMAP g_bitmapDown;  // 0040d840
CIniFile *g_pSettings;  // 0040d858
char g_resPath[0x504];  // 0040d860
char g_locoPath[0x504];  // 0040dd68
HBRUSH g_hBrush;  // 0040e26c
HBITMAP g_hBmpReleased;  // 0040e270
HBITMAP g_hBmpDown;  // 0040e274
HBITMAP g_hBmpGrey;  // 0040e278
char g_szNone[4];  // 0040e27c
int g_language = 3;  // 0040b030: 1 Danish .. 9 Swedish, 3 English

int OnCreate(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    RECT rcWindow, rcDesktop;
    GetWindowRect(hwnd, &rcWindow);
    Init();
    DetectLanguage();
    HWND desktop = GetDesktopWindow();
    GetWindowRect(desktop, &rcDesktop);
    if (EqualRect(&rcDesktop, &rcWindow)) {
        char exe[0x80];
        char cmd[0x504];
        STARTUPINFOA si;
        PROCESS_INFORMATION pi;
        g_pSettings->GetString("DIRECTORIES", "Exe", "LOCO.exe", exe, sizeof(exe));
        wsprintfA(cmd, "%s\\%s -s", g_locoPath, exe);
        OutputDebugStringA(cmd);
        OutputDebugStringA("\n");
        memset(&si, 0, sizeof(si));
        memset(&pi, 0, sizeof(pi));
        si.wShowWindow = SW_SHOWNORMAL;
        si.dwFlags = STARTF_USESHOWWINDOW;
        if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, CREATE_DEFAULT_ERROR_MODE, NULL, NULL, &si, &pi)) {
            DWORD err = GetLastError();
            if (err) {
                LPSTR text;
                FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, NULL, err,
                               MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&text, 0, NULL);
                MessageBoxA(NULL, text, "LEGO LOCO", MB_OK);
                LocalFree(text);
            }
        }
        return 0;
    }
    return 1;
}

// the preview: bitmap 111 centered on black
int PaintPreview(HDC hdc, HWND hwnd)
{
    HBITMAP hbm = LoadBitmapA(GetModuleHandleA(NULL), MAKEINTRESOURCE(111));
    if (hbm) {
        BITMAP bm;
        HDC mem;
        HGDIOBJ old;
        RECT rcClient, rcBitmap;
        GetObjectA(hbm, sizeof(bm), &bm);
        mem = CreateCompatibleDC(hdc);
        old = SelectObject(mem, hbm);
        GetClientRect(hwnd, &rcClient);
        FillRect(hdc, &rcClient, (HBRUSH)GetStockObject(BLACK_BRUSH));
        rcBitmap.left = 0;
        rcBitmap.top = 0;
        rcBitmap.right = bm.bmWidth;
        rcBitmap.bottom = bm.bmHeight;
        CenterRect(rcClient, &rcBitmap);
        BitBlt(hdc, rcBitmap.left, rcBitmap.top, bm.bmWidth, bm.bmHeight, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(hbm);
        DeleteDC(mem);
    }
    return 1;
}

int OnClose(UINT msg, WPARAM wParam, LPARAM lParam)
{
    ReleaseCapture();
    if (g_pSettings) {
        delete g_pSettings;
        g_pSettings = NULL;
    }
    return 0;
}

void CenterRect(RECT outer, RECT *r)
{
    int w = r->right - r->left;
    r->left = (outer.right - outer.left) / 2 - w / 2 + outer.left;
    r->right = w + r->left;
    int h = r->bottom - r->top;
    r->top = (outer.bottom - outer.top) / 2 - h / 2 + outer.top;
    r->bottom = h + r->top;
}

// the saved layouts (*.sav) in the game's ScrSaver or SaveGame folder, newest first in the list
LayoutFile *FindLayouts(int screensaverFolder)
{
    char pattern[0x504] = {g_szNone[0]};
    char unused[0x504] = {g_szNone[0]};
    LayoutFile *list = NULL;
    struct _finddata_t fd;
    long h;
    if (screensaverFolder)
        wsprintfA(pattern, "%s\\ScrSaver\\*.sav", g_resPath);
    else
        wsprintfA(pattern, "%s\\SaveGame\\*.sav", g_resPath);
    h = _findfirst(pattern, &fd);
    if (h != -1) {
        do {
            if (fd.name[0] != '.') {
                LayoutFile *f = new LayoutFile;
                f->name[0] = 0;
                f->next = NULL;
                strcpy(f->name, fd.name);
                f->next = list;
                list = f;
            }
        } while (_findnext(h, &fd) == 0);
        _findclose(h);
    }
    return list;
}

int ConfigDialog(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    char text[0x80] = {g_szNone[0]};
    char path[0x80] = {g_szNone[0]};
    switch (msg) {
    case WM_CTLCOLORBTN:
        SetTextColor((HDC)wParam, RGB(0, 0, 0));
        SetBkMode((HDC)wParam, TRANSPARENT);
        return (int)g_hBrush;
    case WM_CTLCOLORDLG:
        SetTextColor((HDC)wParam, RGB(0, 0, 0));
        SetBkMode((HDC)wParam, TRANSPARENT);
        return (int)g_hBrush;
    case WM_CTLCOLORSTATIC:
        SetTextColor((HDC)wParam, RGB(0, 0, 0));
        SetBkMode((HDC)wParam, TRANSPARENT);
        return (int)g_hBrush;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDOK: {
            int sel = SendMessageA(GetDlgItem(hDlg, 1000), CB_GETCURSEL, 0, 0);
            if (sel != CB_ERR) {
                SendMessageA(GetDlgItem(hDlg, 1000), CB_GETLBTEXT, sel, (LPARAM)text);
                if (SendMessageA(GetDlgItem(hDlg, 1000), CB_GETITEMDATA, sel, 0))
                    strcpy(path, "SaveGame\\");
                else
                    strcpy(path, "ScrSaver\\");
                strcat(path, text);
                strcat(path, ".sav");
                g_pSettings->WriteString("ScreenSaver", "Layout", path);
            }
            int random = SendMessageA(GetDlgItem(hDlg, 1002), BM_GETCHECK, 0, 0);
            if (random == BST_CHECKED)
                g_pSettings->WriteInt("ScreenSaver", "Random", TRUE);
            else
                g_pSettings->WriteInt("ScreenSaver", "Random", FALSE);
            int sound = SendMessageA(GetDlgItem(hDlg, 1004), BM_GETCHECK, 0, 0);
            if (sound == BST_CHECKED)
                g_pSettings->WriteInt("ScreenSaver", "Sound", TRUE);
            else
                g_pSettings->WriteInt("ScreenSaver", "Sound", FALSE);
            DeleteObject(g_hBrush);
            g_hBrush = NULL;
            DeleteObject(g_hBmpReleased);
            DeleteObject(g_hBmpDown);
            DeleteObject(g_hBmpGrey);
            if (g_pSettings) {
                delete g_pSettings;
                g_pSettings = NULL;
            }
            EndDialog(hDlg, sound);
            return TRUE;
        }
        case IDCANCEL:
            DeleteObject(g_hBrush);
            g_hBrush = NULL;
            DeleteObject(g_hBmpReleased);
            DeleteObject(g_hBmpDown);
            DeleteObject(g_hBmpGrey);
            if (g_pSettings) {
                delete g_pSettings;
                g_pSettings = NULL;
            }
            EndDialog(hDlg, FALSE);
            return TRUE;
        }
        break;

    case WM_INITDIALOG: {
        int len;
        if (!Init()) {
            if (g_pSettings) {
                delete g_pSettings;
                g_pSettings = NULL;
            }
            EndDialog(hDlg, TRUE);
            break;
        }
        g_hBmpReleased = LoadBitmapA(GetModuleHandleA(NULL), MAKEINTRESOURCE(109));
        GetObjectA(g_hBmpReleased, sizeof(BITMAP), &g_bitmapReleased);
        g_hBmpDown = LoadBitmapA(GetModuleHandleA(NULL), MAKEINTRESOURCE(110));
        GetObjectA(g_hBmpDown, sizeof(BITMAP), &g_bitmapDown);
        g_hBmpGrey = LoadBitmapA(GetModuleHandleA(NULL), MAKEINTRESOURCE(112));
        GetObjectA(g_hBmpGrey, sizeof(BITMAP), &g_bitmapGrey);
        g_hBrush = CreateSolidBrush(RGB(0xd8, 0xc4, 0xa8));
        DetectLanguage();
        LoadStringLang(114, text, sizeof(text));
        SetWindowTextA(hDlg, text);
        LoadStringLang(115, text, sizeof(text));
        SetWindowTextA(GetDlgItem(hDlg, 1002), text);
        LoadStringLang(116, text, sizeof(text));
        SetWindowTextA(GetDlgItem(hDlg, 1001), text);
        LoadStringLang(117, text, sizeof(text));
        SetWindowTextA(GetDlgItem(hDlg, IDOK), text);
        LoadStringLang(118, text, sizeof(text));
        SetWindowTextA(GetDlgItem(hDlg, IDCANCEL), text);
        LoadStringLang(121, text, sizeof(text));
        SetWindowTextA(GetDlgItem(hDlg, 1004), text);
        LayoutFile *list = FindLayouts(1);
        while (list) {
            len = strlen(list->name);
            list->name[len - 4] = 0;
            int i = SendMessageA(GetDlgItem(hDlg, 1000), CB_ADDSTRING, 0, (LPARAM)list->name);
            if (i != CB_ERR && i != CB_ERRSPACE)
                SendMessageA(GetDlgItem(hDlg, 1000), CB_SETITEMDATA, i, 0);
            LayoutFile *f = list;
            list = list->next;
            delete f;
        }
        list = FindLayouts(0);
        while (list) {
            len = strlen(list->name);
            list->name[len - 4] = 0;
            int i = SendMessageA(GetDlgItem(hDlg, 1000), CB_ADDSTRING, 0, (LPARAM)list->name);
            if (i != CB_ERR && i != CB_ERRSPACE)
                SendMessageA(GetDlgItem(hDlg, 1000), CB_SETITEMDATA, i, 1);
            LayoutFile *f = list;
            list = list->next;
            delete f;
        }
        g_pSettings->GetString("ScreenSaver", "Layout", "ScrSaver\\ss800.sav", text, sizeof(text));
        len = strlen(text);
        text[len - 4] = 0;
        SendMessageA(GetDlgItem(hDlg, 1000), CB_SELECTSTRING, 0, (LPARAM)(text + 9));
        int random = g_pSettings->GetInt("ScreenSaver", "Random", 1);
        if (random != 0)
            SendMessageA(GetDlgItem(hDlg, 1002), BM_SETCHECK, BST_CHECKED, 0);
        else
            SendMessageA(GetDlgItem(hDlg, 1002), BM_SETCHECK, BST_UNCHECKED, 0);
        int sound = g_pSettings->GetInt("ScreenSaver", "Sound", 0);
        if (sound != 0)
            SendMessageA(GetDlgItem(hDlg, 1004), BM_SETCHECK, BST_CHECKED, 0);
        else
            SendMessageA(GetDlgItem(hDlg, 1004), BM_SETCHECK, BST_UNCHECKED, 0);
        break;
    }

    case WM_DRAWITEM: {
        DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)lParam;
        int down = 0;
        if (dis->CtlType == ODT_BUTTON) {
            char label[0x200] = {g_szNone[0]};
            HBITMAP hbm;
            COLORREF color;
            BITMAP *bm;
            HDC mem;
            HGDIOBJ old;
            int mode, bk;
            COLORREF oldColor;
            GetWindowTextA(dis->hwndItem, label, sizeof(label));
            if ((dis->itemState & ODS_DISABLED) == ODS_DISABLED) {
                hbm = g_hBmpGrey;
                color = RGB(0x5c, 0x5c, 0x5c);
                bm = &g_bitmapGrey;
            } else if ((dis->itemState & ODS_SELECTED) == ODS_SELECTED) {
                hbm = g_hBmpDown;
                color = RGB(0, 0, 0);
                bm = &g_bitmapDown;
                down = 1;
            } else {
                hbm = g_hBmpReleased;
                color = RGB(0, 0, 0);
                bm = &g_bitmapReleased;
            }
            mem = CreateCompatibleDC(dis->hDC);
            old = SelectObject(mem, hbm);
            mode = SetStretchBltMode(dis->hDC, HALFTONE);
            StretchBlt(dis->hDC, dis->rcItem.left, dis->rcItem.top, dis->rcItem.right - dis->rcItem.left,
                       dis->rcItem.bottom - dis->rcItem.top, mem, 0, 0, bm->bmWidth, bm->bmHeight, SRCCOPY);
            SelectObject(mem, old);
            DeleteDC(mem);
            SetStretchBltMode(dis->hDC, mode);
            oldColor = SetTextColor(dis->hDC, color);
            bk = SetBkMode(dis->hDC, TRANSPARENT);
            dis->rcItem.top += down;
            DrawTextA(dis->hDC, label, strlen(label), &dis->rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SetTextColor(dis->hDC, oldColor);
            SetBkMode(dis->hDC, bk);
            return TRUE;
        }
        break;
    }
    }
    return FALSE;
}

// read lego.ini's place from the registry and open it
int Init()
{
    char path[0x500];
    if (!GetLocoPath(path))
        return 0;
    strcpy(g_locoPath, path);
    strcat(path, "\\");
    strcat(path, "lego.ini");
    OutputDebugStringA(path);
    OutputDebugStringA("\n");
    g_pSettings = new CIniFile(path);
    g_pSettings->GetString("DIRECTORIES", "res", g_szNone, g_resPath, 0x504);
    return 1;
}

int GetLocoPath(char *out)
{
    char path[0x504];
    if (RegQueryString("SOFTWARE\\Intelligent Games\\LEGO LOCO\\Path", path, sizeof(path))) {
        strcpy(out, path);
        return 1;
    }
    *out = 0;
    return 0;
}

int RegQueryString(const char *subkey, char *out, DWORD size)
{
    HKEY key;
    LONG r = RegOpenKeyExA(HKEY_LOCAL_MACHINE, subkey, 0, KEY_READ, &key);
    if (r == ERROR_SUCCESS) {
        DWORD type = 0;
        r = RegQueryValueExA(key, NULL, NULL, &type, (LPBYTE)out, &size);
        RegCloseKey(key);
        if (r == ERROR_SUCCESS)
            return 1;
        *out = 0;
    }
    return 0;
}

// STAND-IN (INFERRED.md): dropped by the linker; the import slots need its two registry imports, and its size
// sets which copy of the C runtime's _strncnt the linker keeps. tools/scr_build.py checks it is not in the exe.
int StandIn_RegSetString(const char *subkey, const char *name, const char *value)
{
    char path[MAX_PATH];
    HKEY key;
    DWORD how;
    wsprintfA(path, "Software\\LEGO Media\\%s", subkey);
    if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, path, 0, NULL, 0, KEY_WRITE, NULL, &key, &how) != ERROR_SUCCESS)
        return 0;
    LONG r = RegSetValueExA(key, name, 0, REG_SZ, (const BYTE *)value, strlen(value) + 1);
    RegCloseKey(key);
    return r == ERROR_SUCCESS;
}

// lego.ini's [Locale] Language, else the system's language
void DetectLanguage()
{
    char lang[0x400];
    if (g_pSettings) {
        g_pSettings->GetString("Locale", "Language", "NONE", lang, sizeof(lang));
        strupr(lang);
        if (!strcmp(lang, "DANISH")) { g_language = 1; return; }
        if (!strcmp(lang, "DUTCH")) { g_language = 2; return; }
        if (!strcmp(lang, "ENGLISH")) { g_language = 3; return; }
        if (!strcmp(lang, "FRENCH")) { g_language = 4; return; }
        if (!strcmp(lang, "GERMAN")) { g_language = 5; return; }
        if (!strcmp(lang, "ITALIAN")) { g_language = 6; return; }
        if (!strcmp(lang, "NORWEGIAN")) { g_language = 7; return; }
        if (!strcmp(lang, "SPANISH")) { g_language = 8; return; }
        if (!strcmp(lang, "SWEDISH")) { g_language = 9; return; }
    }
    switch (PRIMARYLANGID(GetSystemDefaultLCID())) {
    case LANG_DANISH: g_language = 1; break;
    case LANG_DUTCH: g_language = 2; break;
    case LANG_ENGLISH: g_language = 3; break;
    case LANG_FRENCH: g_language = 4; break;
    case LANG_GERMAN: g_language = 5; break;
    case LANG_ITALIAN: g_language = 6; break;
    case LANG_NORWEGIAN: g_language = 7; break;
    case LANG_CATALAN: case LANG_SPANISH: g_language = 8; break;
    case LANG_SWEDISH: g_language = 9; break;
    default: g_language = 3; break;
    }
}

int LoadStringLang(UINT id, char *buf, int size)
{
    return LoadStringA(GetModuleHandleA(NULL), LanguageStringId(id), buf, size);
}

// each language's strings are a block of the string table
UINT LanguageStringId(UINT id)
{
    switch (g_language) {
    case 0: case 3: break;
    case 1: return id + 0xb0;
    case 2: return id + 0xa6;
    case 4: return id + 0x88;
    case 5: return id + 0x64;
    case 6: return id + 0x92;
    case 7: return id + 0xba;
    case 8: return id + 0x9c;
    case 9: return id + 0xc4;
    }
    return id;
}

