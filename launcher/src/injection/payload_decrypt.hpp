#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <vector>
#include <cstdint>

class PayloadDecrypt {
public:
    static std::vector<uint8_t> decrypt_resource();
    static std::vector<uint8_t> derive_key();
};
