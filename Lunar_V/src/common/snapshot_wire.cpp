// ============================================================
// snapshot_wire.cpp — encode/decode the JV_SNAP shared buffer
// ============================================================
#include "snapshot_wire.hpp"
#include <cstring>

namespace snapwire {

static void put_u32(std::vector<uint8_t>& v, uint32_t x) {
    v.insert(v.end(), (uint8_t*)&x, (uint8_t*)&x + 4);
}
static void put_u64(std::vector<uint8_t>& v, uint64_t x) {
    v.insert(v.end(), (uint8_t*)&x, (uint8_t*)&x + 8);
}
static void put_bytes(std::vector<uint8_t>& v, const void* p, size_t n) {
    v.insert(v.end(), (uint8_t*)p, (uint8_t*)p + n);
}
static void put_wstr(std::vector<uint8_t>& v, const std::wstring& s) {
    uint32_t n = (uint32_t)(s.size() * sizeof(wchar_t));
    put_u32(v, n);
    put_bytes(v, s.data(), n);
}

std::vector<uint8_t> encode(const fs_snap::Snapshot& s) {
    std::vector<uint8_t> out;
    out.reserve(s.byte_count() + 256);
    put_u32(out, MAGIC);
    put_u32(out, VERSION);
    put_u32(out, (uint32_t)s.file_blobs().size());
    for (auto& b : s.file_blobs()) {
        put_u64(out, b.mtime);
        put_u32(out, b.attrs);
        put_wstr(out, b.path);
        put_u32(out, (uint32_t)b.bytes.size());
        put_bytes(out, b.bytes.data(), b.bytes.size());
    }
    put_u32(out, (uint32_t)s.reg_blobs().size());
    for (auto& b : s.reg_blobs()) {
        put_u32(out, (uint32_t)b.mtime);   // reg type
        put_wstr(out, b.key);
        put_u32(out, (uint32_t)b.bytes.size());
        put_bytes(out, b.bytes.data(), b.bytes.size());
    }
    return out;
}

// ---- decode helpers with bounds checking ---------------------------------
namespace {
struct Reader {
    const uint8_t* p;  const uint8_t* end;
    bool ok() const { return p <= end; }
    bool need(size_t n) const { return p + n <= end; }
    uint32_t u32() { if (!need(4)) { p = end + 1; return 0; }
                     uint32_t v; std::memcpy(&v, p, 4); p += 4; return v; }
    uint64_t u64() { if (!need(8)) { p = end + 1; return 0; }
                     uint64_t v; std::memcpy(&v, p, 8); p += 8; return v; }
    void bytes(void* dst, size_t n) {
        if (!need(n)) { p = end + 1; return; }
        std::memcpy(dst, p, n); p += n;
    }
    std::wstring wstr() {
        uint32_t n = u32();
        if (!need(n) || (n & 1)) { p = end + 1; return {}; }
        std::wstring s((size_t)(n / sizeof(wchar_t)), L'\0');
        std::memcpy(s.data(), p, n); p += n;
        return s;
    }
};
} // ns

bool decode(const uint8_t* data, size_t len, fs_snap::Snapshot& out) {
    Reader r{ data, data + len };
    if (r.u32() != MAGIC)   return false;
    if (r.u32() != VERSION) return false;

    uint32_t nf = r.u32();
    for (uint32_t i = 0; i < nf; ++i) {
        fs_snap::Blob b{};
        b.mtime = r.u64();
        b.attrs = r.u32();
        b.path  = r.wstr();
        uint32_t bl = r.u32();
        b.bytes.resize(bl);
        r.bytes(b.bytes.data(), bl);
        if (!r.ok()) return false;
        out.add_file_blob(std::move(b));
    }
    uint32_t nr = r.u32();
    for (uint32_t i = 0; i < nr; ++i) {
        fs_snap::Blob b{};
        b.mtime = r.u32();
        b.key   = r.wstr();
        uint32_t bl = r.u32();
        b.bytes.resize(bl);
        r.bytes(b.bytes.data(), bl);
        if (!r.ok()) return false;
        out.add_reg_blob(std::move(b));
    }
    return r.ok();
}

} // namespace snapwire
