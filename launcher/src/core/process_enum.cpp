#include "process_enum.hpp"
#include <psapi.h>
#include <algorithm>
#pragma comment(lib, "psapi.lib")

std::vector<ProcessInfo> ProcessEnumerator::enumerate(int top_n) {
    DWORD now = GetTickCount();
    if (now - last_refresh < 2000 && !cached.empty()) return cached;
    refresh();
    if (static_cast<int>(cached.size()) > top_n) {
        cached.resize(top_n);
    }
    return cached;
}

void ProcessEnumerator::refresh() {
    cached.clear();
    DWORD pids[1024];
    DWORD bytes_returned = 0;
    if (!EnumProcesses(pids, sizeof(pids), &bytes_returned)) return;

    DWORD count = bytes_returned / sizeof(DWORD);
    for (DWORD i = 0; i < count; ++i) {
        if (pids[i] == 0) continue;

        HANDLE proc = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pids[i]);
        if (!proc) continue;

        wchar_t name[MAX_PATH] = {};
        HMODULE mod = nullptr;
        DWORD needed = 0;
        if (EnumProcessModules(proc, &mod, sizeof(mod), &needed)) {
            GetModuleBaseNameW(proc, mod, name, MAX_PATH);
        }

        PROCESS_MEMORY_COUNTERS pmc = {};
        pmc.cb = sizeof(pmc);
        SIZE_T memory_mb = 0;
        if (GetProcessMemoryInfo(proc, &pmc, sizeof(pmc))) {
            memory_mb = pmc.WorkingSetSize / (1024 * 1024);
        }

        CloseHandle(proc);

        if (name[0] != 0) {
            cached.push_back({ pids[i], name, memory_mb });
        }
    }

    std::sort(cached.begin(), cached.end(), [](const ProcessInfo& a, const ProcessInfo& b) {
        return a.memory_mb > b.memory_mb;
    });

    last_refresh = GetTickCount();
}
