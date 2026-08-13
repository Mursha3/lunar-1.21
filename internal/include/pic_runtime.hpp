#pragma once

#pragma comment(linker, "/NODEFAULTLIB")

#ifdef _MSC_VER
#pragma warning(disable: 4514 4710 4711 4820)
#endif

typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long long uint64_t;
typedef signed char        int8_t;
typedef signed short       int16_t;
typedef signed int         int32_t;
typedef signed long long   int64_t;
typedef uint64_t           size_t;
typedef int64_t            ptrdiff_t;
typedef uint64_t           uintptr_t;
typedef int64_t            intptr_t;

#define NULL               nullptr
#define TRUE               1
#define FALSE              0

#define CHRONOS_MAX_ENTITIES 256
#define CHRONOS_MAX_HOOKS    16
#define CHRONOS_HEAP_SIZE    (4 * 1024 * 1024)
#define CHRONOS_MAGIC        0xC4520005

#define CHRONOS_ALIGN(x, a) (((x) + ((a) - 1)) & ~((a) - 1))

// MSVC treats memcpy/memset/strlen/strcmp/memmove as intrinsics.
// We define our own with pic_ prefix and macro-redirect so all code
// calling memcpy() transparently routes to our freestanding versions.

inline void* pic_memcpy(void* dst, const void* src, size_t count) {
    auto d = static_cast<uint8_t*>(dst);
    auto s = static_cast<const uint8_t*>(src);
    for (size_t i = 0; i < count; ++i) d[i] = s[i];
    return dst;
}

inline void* pic_memset(void* dst, int val, size_t count) {
    auto d = static_cast<uint8_t*>(dst);
    for (size_t i = 0; i < count; ++i) d[i] = static_cast<uint8_t>(val);
    return dst;
}

inline size_t pic_strlen(const char* str) {
    size_t len = 0;
    while (str[len]) ++len;
    return len;
}

inline int pic_strcmp(const char* a, const char* b) {
    while (*a && *a == *b) { ++a; ++b; }
    return static_cast<int>(static_cast<uint8_t>(*a)) - static_cast<int>(static_cast<uint8_t>(*b));
}

inline void* pic_memmove(void* dst, const void* src, size_t count) {
    auto d = static_cast<uint8_t*>(dst);
    auto s = static_cast<const uint8_t*>(src);
    if (d < s) {
        for (size_t i = 0; i < count; ++i) d[i] = s[i];
    } else {
        for (size_t i = count; i > 0; --i) d[i - 1] = s[i - 1];
    }
    return dst;
}

#define memcpy  pic_memcpy
#define memset  pic_memset
#define strlen  pic_strlen
#define strcmp   pic_strcmp
#define memmove pic_memmove

inline int tolower_ascii(int c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}

inline void secure_zero(volatile void* ptr, size_t size) {
    volatile uint8_t* p = static_cast<volatile uint8_t*>(ptr);
    for (size_t i = 0; i < size; ++i) p[i] = 0;
}

inline int wcslen_manual(const wchar_t* s) {
    int len = 0;
    while (s[len]) ++len;
    return len;
}
