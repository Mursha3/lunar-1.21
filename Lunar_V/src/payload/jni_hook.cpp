// ============================================================
// jni_hook.cpp — JVM discovery + native-side detour engine
// ============================================================
#include "jni_hook.hpp"
#include "nt.hpp"
#include <windows.h>
#include <psapi.h>
#include <cstring>

namespace jh {

struct JNIInvokeInterface_ {
    void* r1; void* r2; void* r3;
    jint (__stdcall *DestroyJavaVM)(JavaVM*);
    jint (__stdcall *AttachCurrentThread)(JavaVM*, void**, void*);
    jint (__stdcall *DetachCurrentThread)(JavaVM*);
    jint (__stdcall *GetEnv)(JavaVM*, void**, jint);
};

using GetCreatedJavaVMs_t = jint(__stdcall*)(JavaVM**, jint, jint*);

static void* jni_call(JNIEnv* env, int idx, auto... args) {
    auto*** vt = (void***)env;
    using Fn = void*(__stdcall*)(JNIEnv*, decltype(args)...);
    return ((Fn)(*vt)[idx])(env, args...);
}

bool JniHookEngine::attach() {
    HMODULE jvm = GetModuleHandleW(L"jvm.dll");
    if (!jvm) jvm = LoadLibraryW(L"jvm.dll");
    if (!jvm) return false;

    MODULEINFO mi{};
    GetModuleInformation(GetCurrentProcess(), jvm, &mi, sizeof(mi));
    jvm_base_ = (uintptr_t)mi.lpBaseOfDll;
    jvm_size_ = mi.SizeOfImage;

    auto pJNI = (GetCreatedJavaVMs_t)GetProcAddress(jvm, "JNI_GetCreatedJavaVMs");
    if (!pJNI) return false;
    jint n = 0;
    if (pJNI(&vm_, 1, &n) != 0 || n < 1 || !vm_) return false;

    auto** vt = *(JNIInvokeInterface_***)vm_;
    if (vt->GetEnv(vm_, (void**)&env_, 0x00010006 /*JNI_VERSION_10*/) != 0)
        vt->AttachCurrentThread(vm_, (void**)&env_, nullptr);
    return env_ != nullptr;
}

uintptr_t JniHookEngine::scan(const uint8_t* pat, const char* mask) const {
    size_t plen = std::strlen(mask);
    auto*  base = (const uint8_t*)jvm_base_;
    for (size_t i = 0; i + plen < jvm_size_; ++i) {
        bool ok = true;
        for (size_t j = 0; j < plen; ++j)
            if (mask[j] == 'x' && base[i+j] != pat[j]) { ok = false; break; }
        if (ok) return (uintptr_t)(base + i);
    }
    return 0;
}

void* JniHookEngine::find_class_method(const char* cls, const char* method,
                                       const char* sig) {
    auto klass = jni_call(env_, 6, cls);
    if (!klass) return nullptr;
    auto mid = jni_call(env_, 33, klass, method, sig);
    if (!mid) return nullptr;
    return *(void**)((uint8_t*)mid + 0x50);
    (void)sig;
}

static constexpr size_t JMP_LEN = 14;

Hook JniHookEngine::install(void* target, void* detour) {
    Hook h{ target, detour, {}, nullptr };
    DWORD op = 0;
    VirtualProtect(target, JMP_LEN, PAGE_EXECUTE_READWRITE, &op);
    std::memcpy(h.saved, target, JMP_LEN);

    h.trampoline = VirtualAlloc(nullptr, 32, MEM_COMMIT|MEM_RESERVE,
                                PAGE_EXECUTE_READWRITE);
    std::memcpy(h.trampoline, h.saved, JMP_LEN);
    uint8_t* tb = (uint8_t*)h.trampoline + JMP_LEN;
    tb[0]=0xFF; tb[1]=0x25; *(uint32_t*)(tb+2)=0;
    *(uint64_t*)(tb+6) = (uint64_t)((uint8_t*)target + JMP_LEN);

    uint8_t* tp = (uint8_t*)target;
    tp[0]=0xFF; tp[1]=0x25; *(uint32_t*)(tp+2)=0;
    *(uint64_t*)(tp+6) = (uint64_t)detour;

    VirtualProtect(target, JMP_LEN, op, &op);
    FlushInstructionCache(GetCurrentProcess(), target, JMP_LEN);
    hooks_.push_back(h);
    return h;
}

void JniHookEngine::uninstall(Hook& h) {
    DWORD op = 0;
    VirtualProtect(h.target, JMP_LEN, PAGE_EXECUTE_READWRITE, &op);
    std::memcpy(h.target, h.saved, JMP_LEN);
    VirtualProtect(h.target, JMP_LEN, op, &op);
    FlushInstructionCache(GetCurrentProcess(), h.target, JMP_LEN);
    if (h.trampoline) VirtualFree(h.trampoline, 0, MEM_RELEASE);
    h.trampoline = nullptr;
}

void JniHookEngine::uninstall_all() {
    for (auto& h : hooks_) uninstall(h);
    hooks_.clear();
}

} // namespace jh
