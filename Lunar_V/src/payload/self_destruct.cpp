// ============================================================
// self_destruct.cpp — F12 teardown, wired to esp::shutdown
// ============================================================
#include "self_destruct.hpp"
#include <windows.h>
#include <cstring>

namespace sd {

static DestructCtx g_ctx{};
static volatile LONG g_arming = 0;

static DWORD WINAPI detonate(LPVOID) {
    if (InterlockedExchange(&g_arming, 1)) return 0;

    // Ordered teardown — swap any two of these and it crashes:
    //   1) ESP shutdown  — drain glfw hook, drop JNI globals
    if (g_ctx.pre_unhook) g_ctx.pre_unhook();
    //   2) JVM opcode restore — puts jvm.dll back to original bytes
    if (g_ctx.hooks) g_ctx.hooks->uninstall_all();
    //   3) Forensic restore — bytes back on Prefetch, Amcache, BAM, USN
    if (g_ctx.snap)  g_ctx.snap->restore();

    //   4) Zero + free the mapped image on an EXTERNAL thread whose stack
    //      lives outside our .text — we can't ret into freed pages.
    static uint8_t stub[] = {
        0x48,0x8B,0x01,                     // mov rax, [rcx]
        0x48,0x8B,0x51,0x08,                // mov rdx, [rcx+8]
        0x48,0x8B,0xF8,                     // mov rdi, rax
        0x48,0x8B,0xCA,                     // mov rcx, rdx
        0x32,0xC0,                          // xor al, al
        0xF3,0xAA,                          // rep stosb
        0x48,0xB8, 0,0,0,0,0,0,0,0,         // mov rax, NtFreeVirtualMemory
        0xFF,0xD0,                          // call rax
        0x48,0x31,0xC9,                     // xor rcx,rcx
        0x48,0x31,0xD2,                     // xor rdx,rdx
        0x48,0xB8, 0,0,0,0,0,0,0,0,         // mov rax, NtTerminateThread
        0xFF,0xE0,                          // jmp rax
    };
    void* exec = VirtualAlloc(nullptr, sizeof(stub), MEM_COMMIT|MEM_RESERVE,
                              PAGE_EXECUTE_READWRITE);
    if (!exec) return 0;
    std::memcpy(exec, stub, sizeof(stub));

    HMODULE ntd  = GetModuleHandleW(L"ntdll.dll");
    void*   pF   = (void*)GetProcAddress(ntd, "NtFreeVirtualMemory");
    void*   pT   = (void*)GetProcAddress(ntd, "NtTerminateThread");
    std::memcpy((uint8_t*)exec + 20, &pF, 8);
    std::memcpy((uint8_t*)exec + 40, &pT, 8);

    struct Arg { void* base; size_t size; };
    auto* arg = (Arg*)VirtualAlloc(nullptr, 0x1000, MEM_COMMIT|MEM_RESERVE,
                                   PAGE_READWRITE);
    arg->base = g_ctx.mapped_base;
    arg->size = g_ctx.mapped_size;

    CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)exec, arg, 0, nullptr);
    return 0;
}

static DWORD WINAPI hotkey_poll(LPVOID) {
    // F12 = detonate. Polling GetAsyncKeyState avoids RegisterHotKey which
    // writes to HKCU\Software\Microsoft\Windows\CurrentVersion\Explorer —
    // a key we just snapshotted.
    for (;;) {
        if (GetAsyncKeyState(VK_F12) & 0x8000) {
            CreateThread(nullptr, 0, detonate, nullptr, 0, nullptr);
            return 0;
        }
        Sleep(30);
    }
}

void install_hotkey(DestructCtx ctx) {
    g_ctx = ctx;
    g_ctx.hotkey_thread = CreateThread(nullptr, 0, hotkey_poll, nullptr,
                                       0, nullptr);
}

} // namespace sd
