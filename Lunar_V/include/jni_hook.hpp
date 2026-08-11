// ============================================================
// jni_hook.hpp — JVM discovery + generic native-side JNI hook engine
// (distinct from esp/jni_cache.h which caches Minecraft class IDs)
// ============================================================
#pragma once
#include <cstdint>
#include <vector>

using jint = int32_t;
struct JavaVM; struct JNIEnv;

namespace jh {

struct Hook {
    void*   target;
    void*   detour;
    uint8_t saved[16];
    void*   trampoline;
};

class JniHookEngine {
public:
    bool  attach();
    void* find_class_method(const char* cls, const char* m, const char* sig);
    Hook  install(void* target, void* detour);
    void  uninstall(Hook& h);
    void  uninstall_all();
    JavaVM* vm()  const { return vm_;  }
    JNIEnv* env() const { return env_; }

private:
    JavaVM*            vm_       = nullptr;
    JNIEnv*            env_      = nullptr;
    std::vector<Hook>  hooks_;
    uintptr_t          jvm_base_ = 0;
    size_t             jvm_size_ = 0;
    uintptr_t scan(const uint8_t* pat, const char* mask) const;
};

} // namespace jh
