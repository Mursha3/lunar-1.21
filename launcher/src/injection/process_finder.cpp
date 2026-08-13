#include "process_finder.hpp"
#include <tlhelp32.h>

DWORD ProcessFinder::find_javaw() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;

    PROCESSENTRY32W pe;
    pe.dwSize = sizeof(pe);
    DWORD found_pid = 0;

    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, L"javaw.exe") == 0) {
                found_pid = pe.th32ProcessID;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }

    CloseHandle(snap);
    return found_pid;
}

DWORD ProcessFinder::find_lunar() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;

    PROCESSENTRY32W pe;
    pe.dwSize = sizeof(pe);
    DWORD found_pid = 0;

    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, L"lunarclient.exe") == 0) {
                found_pid = pe.th32ProcessID;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }

    CloseHandle(snap);
    return found_pid;
}

bool ProcessFinder::is_minecraft_loaded() {
    DWORD pid = find_javaw();
    if (pid == 0) return false;

    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!proc) return false;

    FILETIME creation, exit_time, kernel_time, user_time;
    if (!GetProcessTimes(proc, &creation, &exit_time, &kernel_time, &user_time)) {
        CloseHandle(proc);
        return false;
    }

    FILETIME now_ft;
    GetSystemTimeAsFileTime(&now_ft);

    ULARGE_INTEGER start_time, current_time;
    start_time.LowPart = creation.dwLowDateTime;
    start_time.HighPart = creation.dwHighDateTime;
    current_time.LowPart = now_ft.dwLowDateTime;
    current_time.HighPart = now_ft.dwHighDateTime;

    ULONGLONG elapsed_100ns = current_time.QuadPart - start_time.QuadPart;
    ULONGLONG five_seconds = 50000000ULL;

    CloseHandle(proc);
    return elapsed_100ns >= five_seconds;
}

HANDLE ProcessFinder::open_for_injection(DWORD pid) {
    return OpenProcess(
        PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION |
        PROCESS_CREATE_THREAD |
        PROCESS_QUERY_INFORMATION | PROCESS_QUERY_LIMITED_INFORMATION,
        FALSE, pid
    );
}
