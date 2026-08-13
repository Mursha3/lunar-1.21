#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdio>

class DebugLog {
public:
    static void init() {
        char path[MAX_PATH];
        GetModuleFileNameA(nullptr, path, MAX_PATH);
        char* last = strrchr(path, '\\');
        if (last) *(last + 1) = 0;
        strcat_s(path, "chronos_debug.log");
        fopen_s(&file, path, "w");
        if (file) {
            fprintf(file, "=== Chronos Debug Log ===\n");
            fflush(file);
        }
    }

    static void log(const char* fmt, ...) {
        if (!file) return;
        DWORD tick = GetTickCount();
        fprintf(file, "[%u.%03u] ", tick / 1000, tick % 1000);
        va_list args;
        va_start(args, fmt);
        vfprintf(file, fmt, args);
        va_end(args);
        fprintf(file, "\n");
        fflush(file);
    }

    static void cleanup() {
        if (file) { fclose(file); file = nullptr; }
    }

private:
    static inline FILE* file = nullptr;
};
