// Freestanding CRT stubs for /NODEFAULTLIB builds.
// MSVC won't let you define memcpy/memset directly (C2169).
// We define under alternate names and use /alternatename linker directive.

typedef unsigned long long pic_size_t;

extern "C" {

int _fltused = 1;

#pragma comment(linker, "/alternatename:memcpy=pic_memcpy_link")
#pragma comment(linker, "/alternatename:memset=pic_memset_link")

void* pic_memcpy_link(void* dst, const void* src, pic_size_t count) {
    auto d = static_cast<unsigned char*>(dst);
    auto s = static_cast<const unsigned char*>(src);
    for (pic_size_t i = 0; i < count; ++i) d[i] = s[i];
    return dst;
}

void* pic_memset_link(void* dst, int val, pic_size_t count) {
    auto d = static_cast<unsigned char*>(dst);
    for (pic_size_t i = 0; i < count; ++i) d[i] = static_cast<unsigned char>(val);
    return dst;
}

} // extern "C"
