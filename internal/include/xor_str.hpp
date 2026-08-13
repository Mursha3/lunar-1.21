#pragma once
#include "pic_runtime.hpp"

namespace xor_detail {

constexpr uint8_t XOR_KEY[] = { 0x4B, 0x52, 0x30, 0x4E, 0x30, 0x53 };
constexpr int XOR_KEY_LEN = 6;

template<int N>
struct XorData {
    char data[N];

    constexpr XorData(const char(&s)[N]) : data{} {
        for (int i = 0; i < N; ++i) {
            data[i] = static_cast<char>(s[i] ^ XOR_KEY[i % XOR_KEY_LEN]);
        }
    }
};

template<int N>
struct XorString {
    char encrypted[N];
    int length;

    constexpr XorString(const XorData<N>& d) : encrypted{}, length(N) {
        for (int i = 0; i < N; ++i) encrypted[i] = d.data[i];
    }

    void decrypt_into(char* out) const {
        for (int i = 0; i < length; ++i) {
            out[i] = static_cast<char>(encrypted[i] ^ XOR_KEY[i % XOR_KEY_LEN]);
        }
        out[length - 1] = 0;
    }

    int size() const { return length; }
};

}

#define XOR_ENCRYPTED(s) ([]() constexpr { \
    constexpr xor_detail::XorData<sizeof(s)> _xd(s); \
    constexpr xor_detail::XorString<sizeof(s)> _xs(_xd); \
    return _xs; \
}())
