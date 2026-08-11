// ============================================================
// payloadmain.cpp — payload.dll DllMain + init pipeline
//
// Wire order inside javaw.exe (F12 later triggers reverse order):
//   1) Open Local\JV_SNAP,  deserialize into g_snap
//   2) g_hooks.attach()  — JVM discovery, JNIEnv acquisition
//   3) esp::jni_cache_init(vm)  — cache all Minecraft 1.21 IDs
//   4) esp::init(vm)     — MinHook on glfwSwapBuffers
//   5) sd::install_hotkey — F12 poll thread
//   6) Signal Local\JV_READY so the loader can exit cleanly
// ============================================================
#include "jni_hook.hpp"
#include "jni_cache.h"
#include "esp_hook.h"
#include "forensic_snapshot.hpp"
#include "snapshot_wire.hpp"
#include "self_destruct.hpp"
#include <windows.h>
#include <cstring>

static jh::JniHookEngine g_hooks;
static fs_snap::Snapshot g_snap;
static void*  g_mapped_base = nullptr;
static size_t g_mapped_size = 0;

// Deserialize the loader's snapshot out of the named section.
static bool consume_snapshot() {
    HANDLE sec = OpenFileMappingW(FILE_MAP_READ, FALSE, L"Local\\JV_SNAP");
    if (!sec) return false;
    auto* view = (const uint8_t*)MapViewOfFile(sec, FILE_MAP_READ, 0, 0, 0);
    if (!view) { CloseHandle(sec); return false; }
    uint32_t len = 0;
    std::memcpy(&len, view, 4);
    bool ok = snapwire::decode(view + 4, len, g_snap);
    UnmapViewOfFile(view);
    CloseHandle(sec);
    return ok;
}

// The self-destruct front-end that will be called before JVM opcode restore.
static void pre_unhook_cb() { esp::shutdown(); }

// SizeOfImage is written into the mapped module's OptionalHeader — read it
// from our own base so self_destruct knows how many bytes to zero.
static size_t compute_self_size(HMODULE self) {
    auto*    dos = (const uint8_t*)self;
    uint32_t lf  = *(uint32_t*)(dos + 0x3C);
    return   *(uint32_t*)(dos + lf + 0x50);   // OptionalHeader.SizeOfImage
}

static DWORD WINAPI init_thread(LPVOID param) {
    HMODULE self = (HMODULE)param;
    g_mapped_base = (void*)self;
    g_mapped_size = compute_self_size(self);

    // Step 1 — snapshot handoff from loader
    consume_snapshot();

    // Step 2 — JVM
    if (!g_hooks.attach()) return 1;

    // Step 3 — cache Minecraft IDs (Mojang mappings, native Lunar 1.21)
    if (!esp::jni_cache_init(g_hooks.vm())) return 2;

    // Step 4 — ESP hook on glfwSwapBuffers
    if (!esp::init(g_hooks.vm())) return 3;

    // Step 5 — F12 teardown
    sd::install_hotkey({
        /* .hooks         = */ &g_hooks,
        /* .snap          = */ &g_snap,
        /* .mapped_base   = */ g_mapped_base,
        /* .mapped_size   = */ g_mapped_size,
        /* .hotkey_thread = */ nullptr,
        /* .pre_unhook    = */ &pre_unhook_cb,
    });

    // Step 6 — tell loader we're live so it can exit
    HANDLE ready = OpenEventW(EVENT_MODIFY_STATE, FALSE, L"Local\\JV_READY");
    if (ready) { SetEvent(ready); CloseHandle(ready); }
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE hInst, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        // *No DisableThreadLibraryCalls — we were manual-mapped, so we are
        // NOT in PEB->InLoadOrderModuleList; loader-lock callbacks never
        // reach us in the first place.*
        CreateThread(nullptr, 0, init_thread, hInst, 0, nullptr);
    }
    return TRUE;
}
