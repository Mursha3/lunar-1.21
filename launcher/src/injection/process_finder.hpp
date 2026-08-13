#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

class ProcessFinder {
public:
    static DWORD  find_javaw();
    static DWORD  find_lunar();
    static bool   is_minecraft_loaded();
    static HANDLE open_for_injection(DWORD pid);
};
