// ============================================================
// manual_mapper.hpp — fileless PE mapper into remote javaw.exe
// ============================================================
#pragma once
#include "nt.hpp"
#include <span>
#include <cstdint>

namespace mm {

struct MappedImage {
    void*    remote_base;     // base in target VA
    size_t   image_size;      // SizeOfImage
    void*    remote_entry;    // DllMain thunk address
    void*    remote_thread;   // handle from NtCreateThreadEx
};

// Map an in-memory PE image (never touches disk). The DLL never appears in
// the PEB InLoadOrder list — dodges detect.ac v3.3.9 "Attach" enumeration.
[[nodiscard]] MappedImage map(void* target_process,
                              std::span<const uint8_t> dll_image);

} // namespace mm
