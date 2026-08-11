// ============================================================
// forensic_snapshot.hpp — capture / restore critical artifacts
// ============================================================
#pragma once
#include <windows.h>
#include <cstdint>
#include <string>
#include <vector>

namespace fs_snap {

struct Blob {
    std::vector<uint8_t> bytes;
    uint64_t             mtime;   // FILETIME for files; REG_TYPE for reg values
    uint32_t             attrs;
    std::wstring         path;    // file path OR "HKLM\subkey\?value"
    std::wstring         key;     // reg identifier
};

class Snapshot {
public:
    bool capture();                  // loader side
    bool restore();                  // payload side

    // Serialization surface used by snapshot_wire.
    const std::vector<Blob>& file_blobs() const { return file_blobs_; }
    const std::vector<Blob>& reg_blobs()  const { return reg_blobs_;  }
    void add_file_blob(Blob b) { file_blobs_.push_back(std::move(b)); }
    void add_reg_blob (Blob b) { reg_blobs_.push_back (std::move(b)); }

    size_t byte_count() const;

private:
    std::vector<Blob> file_blobs_;
    std::vector<Blob> reg_blobs_;

    bool cap_dir_files(const wchar_t* dir, const wchar_t* mask);
    bool cap_reg_value(HKEY root, const wchar_t* subkey, const wchar_t* value);
    bool cap_reg_subtree(HKEY root, const wchar_t* subkey);

    bool restore_file(const Blob&);
    bool restore_reg(const Blob&);
};

} // namespace fs_snap
