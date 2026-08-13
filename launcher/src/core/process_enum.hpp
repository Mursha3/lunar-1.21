#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <string>
#include <vector>

struct ProcessInfo {
    DWORD        pid;
    std::wstring name;
    SIZE_T       memory_mb;
};

class ProcessEnumerator {
public:
    std::vector<ProcessInfo> enumerate(int top_n = 5);
    void refresh();

private:
    std::vector<ProcessInfo> cached;
    DWORD                    last_refresh = 0;
};
