#pragma once
#include "../../include/xor_str.hpp"
#include "memory_manager.hpp"

class StringVault {
public:
    static bool initialize();
    static char* decrypt_to_buffer(const char* encrypted, int length);
    static void wipe(char* str, int length);
};

#define SV_DECRYPT(xor_str) \
    ([&]() -> char* { \
        auto xs = xor_str; \
        char* buf = static_cast<char*>(MemoryManager::alloc(xs.size())); \
        xs.decrypt_into(buf); \
        return buf; \
    }())

#define SV_WIPE(buf, xor_str) \
    do { \
        auto xs = xor_str; \
        MemoryManager::zero_and_free(buf, xs.size()); \
    } while(0)
