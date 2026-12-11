// LEGO LOCO.scr: the settings file class (00401000-004010cd).
#include "locoscr.h"

CIniFile::CIniFile(const char *path)
{
    strcpy(m_path, path);
    m_unused = 0;
}

CIniFile::~CIniFile()
{
}

UINT CIniFile::GetInt(const char *section, const char *key, int def)
{
    return GetPrivateProfileIntA(section, key, def, m_path);
}

DWORD CIniFile::GetString(const char *section, const char *key, const char *def, char *buf, DWORD size)
{
    return GetPrivateProfileStringA(section, key, def, buf, size, m_path);
}

BOOL CIniFile::WriteInt(const char *section, const char *key, int value)
{
    char text[100];
    _itoa(value, text, 10);
    return WritePrivateProfileStringA(section, key, text, m_path);
}

BOOL CIniFile::WriteString(const char *section, const char *key, const char *value)
{
    return WritePrivateProfileStringA(section, key, value, m_path);
}

// WM_CREATE: run as the full-screen saver (the window covers the desktop), start LOCO.exe -s
