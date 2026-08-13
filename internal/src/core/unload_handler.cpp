#include "unload_handler.hpp"
#include "memory_manager.hpp"
#include "../hooks/hook_manager.hpp"
#include "../jvm/jvm_bridge.hpp"

SharedState*    UnloadHandler::shared         = nullptr;
volatile bool   UnloadHandler::unloading      = false;
volatile bool   UnloadHandler::rendering      = false;
HANDLE          UnloadHandler::mapping_handle = INVALID_HANDLE_VALUE;
DWORD           UnloadHandler::launcher_pid   = 0;

bool UnloadHandler::initialize() {
    DWORD pid = ApiResolver::api.get_current_process_id();

    char mapping_name[64];
    const char prefix[] = "Local\\ChronosShared_PID";
    int pos = 0;
    for (int i = 0; prefix[i]; ++i) mapping_name[pos++] = prefix[i];

    DWORD tmp = pid;
    char digits[12];
    int dcount = 0;
    if (tmp == 0) { digits[dcount++] = '0'; }
    else { while (tmp > 0) { digits[dcount++] = '0' + (tmp % 10); tmp /= 10; } }
    for (int i = dcount - 1; i >= 0; --i) mapping_name[pos++] = digits[i];
    mapping_name[pos] = 0;

    mapping_handle = ApiResolver::api.open_file_mapping_a(FILE_MAP_ALL_ACCESS, 0, mapping_name);
    if (!mapping_handle || mapping_handle == INVALID_HANDLE_VALUE) return false;

    shared = static_cast<SharedState*>(
        ApiResolver::api.map_view_of_file(mapping_handle, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(SharedState))
    );
    if (!shared) {
        ApiResolver::api.close_handle(mapping_handle);
        return false;
    }

    if (shared->magic != CHRONOS_MAGIC) {
        ApiResolver::api.unmap_view_of_file(shared);
        ApiResolver::api.close_handle(mapping_handle);
        shared = nullptr;
        return false;
    }

    launcher_pid = shared->launcher_pid;
    return true;
}

bool UnloadHandler::is_unload_requested() {
    if (shared && shared->unload_requested) {
        if (shared) shared->debug_hook_flags |= 0x100;  // unload reason: shared request
        return true;
    }

    // Unload key = Ctrl+End (not just End — avoids accidental unloads)
    if (ApiResolver::api.get_async_key_state) {
        bool ctrl_down = (ApiResolver::api.get_async_key_state(0x11) & 0x8000) != 0;  // VK_CONTROL
        bool key_down  = (ApiResolver::api.get_async_key_state(Config::settings.unload_key) & 0x8000) != 0;
        if (ctrl_down && key_down) {
            if (shared) shared->debug_hook_flags |= 0x200;  // unload reason: hotkey
            return true;
        }
    }

    // OpenProcess check DISABLED — it was misfiring and unloading the module ~5s
    // after injection despite the launcher being alive. Launcher-death detection
    // will be re-added later with a proper heartbeat mechanism.

    return false;
}

bool UnloadHandler::is_unloading() {
    return unloading;
}

void UnloadHandler::set_rendering(bool state) {
    rendering = state;
}

void UnloadHandler::check_and_unload() {
    if (unloading) return;
    if (is_unload_requested()) {
        perform_unload();
    }
}

void UnloadHandler::perform_unload() {
    unloading = true;

    DWORD wait_start = ApiResolver::api.get_tick_count();
    while (rendering) {
        if (ApiResolver::api.get_tick_count() - wait_start > 100) break;
    }

    HookManager::remove_all();

    JNIBridge::cleanup();

    MemoryManager::cleanup();

    if (shared) {
        shared->unload_complete = true;
        ApiResolver::api.sleep(15);
        secure_zero(shared, sizeof(SharedState));
        ApiResolver::api.unmap_view_of_file(shared);
        shared = nullptr;
    }

    if (mapping_handle && mapping_handle != INVALID_HANDLE_VALUE) {
        ApiResolver::api.close_handle(mapping_handle);
        mapping_handle = INVALID_HANDLE_VALUE;
    }
}
