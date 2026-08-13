#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstdint>
#include "../../internal/include/shared_types.hpp"

class Injector {
public:
    static bool inject(DWORD pid, const uint8_t* payload, size_t size);
    static bool create_shared_memory(DWORD pid, DWORD launcher_pid);
    static bool wait_for_completion(DWORD pid, int timeout_ms);
    static void request_unload(DWORD pid);
    static bool wait_for_unload(DWORD pid, int timeout_ms);
    static void cleanup_shared_memory(DWORD pid);
    static SharedState* get_shared_view() { return shared_view; }

private:
    static HANDLE shared_mapping;
    static SharedState* shared_view;

    static DWORD find_best_thread(DWORD pid);
};
