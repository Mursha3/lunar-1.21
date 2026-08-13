#include "string_vault.hpp"

bool StringVault::initialize() {
    return true;
}

char* StringVault::decrypt_to_buffer(const char* encrypted, int length) {
    char* buf = static_cast<char*>(MemoryManager::alloc(length));
    if (!buf) return nullptr;
    for (int i = 0; i < length; ++i) {
        buf[i] = encrypted[i] ^ xor_detail::XOR_KEY[i % xor_detail::XOR_KEY_LEN];
    }
    buf[length - 1] = 0;
    return buf;
}

void StringVault::wipe(char* str, int length) {
    if (str) {
        MemoryManager::zero_and_free(str, length);
    }
}
