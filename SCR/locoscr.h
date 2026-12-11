// LEGO LOCO.scr: what the game's three files share (the names were chosen for this decomp).
#include <windows.h>
#include <scrnsave.h>
#include <string.h>
#include <io.h>
#include <stdlib.h>


// the screensaver's settings file, <LEGO LOCO folder>\lego.ini
class CIniFile {
public:
    CIniFile(const char *path);
    virtual ~CIniFile();
    UINT GetInt(const char *section, const char *key, int def);
    DWORD GetString(const char *section, const char *key, const char *def, char *buf, DWORD size);
    BOOL WriteInt(const char *section, const char *key, int value);
    BOOL WriteString(const char *section, const char *key, const char *value);

    char m_path[MAX_PATH];
    int m_unused;
};

// one saved layout found on disk (FindLayouts)
struct LayoutFile {
    char name[0x504];
    LayoutFile *next;
};

extern BITMAP g_bitmapGrey;
extern BITMAP g_bitmapReleased;
extern BITMAP g_bitmapDown;
extern CIniFile *g_pSettings;
extern char g_resPath[0x504];
extern char g_locoPath[0x504];
extern HBRUSH g_hBrush;
extern HBITMAP g_hBmpReleased;
extern HBITMAP g_hBmpDown;
extern HBITMAP g_hBmpGrey;
extern char g_szNone[4];
extern int g_language;

int Init();
void DetectLanguage();
int LoadStringLang(UINT id, char *buf, int size);
LayoutFile *FindLayouts(int screensaverFolder);
void CenterRect(RECT outer, RECT *r);
int GetLocoPath(char *out);
int RegQueryString(const char *subkey, char *out, DWORD size);
UINT LanguageStringId(UINT id);

int OnCreate(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
int PaintPreview(HDC hdc, HWND hwnd);
int OnClose(UINT msg, WPARAM wParam, LPARAM lParam);
int ConfigDialog(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam);
