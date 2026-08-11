// ============================================================
// self_destruct.hpp — hotkey teardown coordinator (payload side)
// ============================================================
#pragma once
#include "jni_hook.hpp"
#include "forensic_snapshot.hpp"

namespace sd {

// pre_unhook runs BEFORE JNI opcodes are restored — used to drain the
// glfwSwapBuffers detour and drop cached JNI global refs.
using PreUnhookFn = void(*)();

struct DestructCtx {
    jh::JniHookEngine*  hooks;
    fs_snap::Snapshot*  snap;
    void*               mapped_base;
    size_t              mapped_size;
    void*               hotkey_thread;
    PreUnhookFn         pre_unhook;   // NEW: ESP shutdown pointer
};

void install_hotkey(DestructCtx ctx);

} // namespace sd
