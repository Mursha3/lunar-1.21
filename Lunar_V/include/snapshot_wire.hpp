// ============================================================
// snapshot_wire.hpp — shared serializer for the Local\JV_SNAP mapping
// Both loader (encode) and payload (decode) compile this.
// ============================================================
#pragma once
#include "forensic_snapshot.hpp"
#include <cstdint>
#include <vector>

namespace snapwire {

// On-wire layout:
//   [u32 magic='JVSN'][u32 version=1]
//   [u32 file_count][file_record * file_count]
//   [u32 reg_count ][reg_record  * reg_count ]
// file_record: [u64 mtime][u32 attrs][u32 path_bytes][path_utf16][u32 data_bytes][data]
// reg_record : [u32 reg_type][u32 key_bytes ][key_utf16 ][u32 data_bytes][data]

constexpr uint32_t MAGIC   = 0x4E53564A; // 'JVSN'
constexpr uint32_t VERSION = 1;

// Encode a Snapshot into a flat byte buffer.
std::vector<uint8_t> encode(const fs_snap::Snapshot& s);

// Decode from raw bytes into an empty Snapshot.
bool decode(const uint8_t* data, size_t len, fs_snap::Snapshot& out);

} // namespace snapwire
