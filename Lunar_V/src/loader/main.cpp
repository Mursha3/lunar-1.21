// ============================================================
// main.cpp — loader.exe entry point.
//   1) Enable backup priv + snapshot the forensic surface
//   2) Serialize snapshot into Local\JV_SNAP shared section
//   3) Open javaw.exe by name (never by CreateToolhelp32Snapshot)
//   4) Manual-map payload.dll from RCDATA 101 — never touches disk
//   5) Wait for payload to signal Local\JV_READY, then exit
// ============================================================
#include "nt.hpp"
#include "manual_mapper.hpp"
#include "forensic_snapshot.hpp"
#include "snapshot_wire.hpp"
#include <windows.h>
#include <vector>
#include <cstdint>
#include <cstring>

static std::vector<uint8_t> load_payload_from_resource() {
    HRSRC h = FindResourceW(nullptr, MAKEINTRESOURCEW(101), RT_RCDATA);
    if (!h) return {};
    HGLOBAL g = LoadResource(nullptr, h);
    DWORD   sz = SizeofResource(nullptr, h);
    auto*   p  = (const uint8_t*)LockResource(g);
    return { p, p + sz };
}

static bool publish_snapshot(const fs_snap::Snapshot& snap,
                             HANDLE& sec_out) {
    auto blob = snapwire::encode(snap);
    size_t total = blob.size() + sizeof(uint32_t);
    HANDLE sec = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr,
        PAGE_READWRITE, 0, (DWORD)total, L"Local\\JV_SNAP");
    if (!sec) return false;
    auto* view = (uint8_t*)MapViewOfFile(sec, FILE_MAP_WRITE, 0, 0, total);
    if (!view) { CloseHandle(sec); return false; }
    uint32_t len = (uint32_t)blob.size();
    std::memcpy(view, &len, 4);
    std::memcpy(view + 4, blob.data(), blob.size());
    UnmapViewOfFile(view);
    sec_out = sec;   // caller keeps the handle alive
    return true;
}

int wmain() {
    // Step 1 — capture forensic surface FIRST
    fs_snap::Snapshot snap;
    snap.capture();

    // Step 2 — share it with the payload via named section
    HANDLE sec_handle = nullptr;
    if (!publish_snapshot(snap, sec_handle)) return 1;

    // Named events: payload will set JV_READY after it loads the snap.
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, L"Local\\JV_READY");
    if (!ready) { CloseHandle(sec_handle); return 2; }

    // Step 3 — locate javaw.exe
    uint32_t pid = find_pid(L"javaw.exe");
    if (!pid) { CloseHandle(sec_handle); CloseHandle(ready); return 3; }

    CLIENT_ID   cid{ (void*)(uintptr_t)pid, nullptr };
    OBJECT_ATTRIBUTES oa{ sizeof(oa) };
    void* hProc = nullptr;
    if (NtOpenProcess(&hProc, PROC_ALL, &oa, &cid) != STATUS_SUCCESS) {
        CloseHandle(sec_handle); CloseHandle(ready);
        return 4;
    }

    // Step 4 — pull payload bytes out of our resource, map into javaw
    auto img = load_payload_from_resource();
    if (img.empty()) { NtClose(hProc); CloseHandle(sec_handle); return 5; }

    auto res = mm::map(hProc, img);
    if (!res.remote_base) {
        NtClose(hProc); CloseHandle(sec_handle); CloseHandle(ready);
        return 6;
    }

    // Step 5 — wait for the payload to signal it consumed JV_SNAP
    WaitForSingleObject(ready, 10000);

    // Zero our in-memory copy — a live-RAM scan of the loader (should
    // it survive long enough) recovers nothing.
    SecureZeroMemory(img.data(), img.size());

    NtClose(res.remote_thread);
    NtClose(hProc);
    CloseHandle(ready);
    CloseHandle(sec_handle);
    return 0;
}
