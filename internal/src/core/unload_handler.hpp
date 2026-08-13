#pragma once
#include "api_resolver.hpp"
#include "config.hpp"
#include "../../include/shared_types.hpp"

class UnloadHandler {
public:
    static SharedState*    shared;
    static volatile bool   unloading;
    static volatile bool   rendering;

    static bool initialize();
    static bool is_unload_requested();
    static void perform_unload();
    static bool is_unloading();
    static void check_and_unload();
    static void set_rendering(bool state);

private:
    static HANDLE mapping_handle;
    static DWORD  launcher_pid;
};
