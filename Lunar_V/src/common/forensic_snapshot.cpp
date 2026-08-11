// ============================================================
// forensic_snapshot.cpp — shared: loader captures, payload restores
// ============================================================
#include "forensic_snapshot.hpp"
#include <windows.h>
#include <winternl.h>
#include <winioctl.h>
#include <sddl.h>
#include <cstring>

namespace fs_snap {

// SE_BACKUP_NAME needed to read locked hives without triggering
// LastWriteTime bumps that ac's forensic pass would then flag.
static void enable_backup_priv() {
    HANDLE tk = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(),
        TOKEN_ADJUST_PRIVILEGES|TOKEN_QUERY, &tk)) return;
    LUID luid{};
    if (LookupPrivilegeValueW(nullptr, SE_BACKUP_NAME, &luid)) {
        TOKEN_PRIVILEGES tp{ 1, {{ luid, SE_PRIVILEGE_ENABLED }} };
        AdjustTokenPrivileges(tk, FALSE, &tp, sizeof(tp), nullptr, nullptr);
    }
    CloseHandle(tk);
}

static bool read_all(const wchar_t* path, Blob& out) {
    enable_backup_priv();
    HANDLE h = CreateFileW(path, GENERIC_READ,
        FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_SEQUENTIAL_SCAN,
        nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER sz{}; GetFileSizeEx(h, &sz);
    out.bytes.resize((size_t)sz.QuadPart);
    DWORD rd = 0;
    ReadFile(h, out.bytes.data(), (DWORD)sz.QuadPart, &rd, nullptr);
    FILETIME cr{}, ac{}, wr{};
    GetFileTime(h, &cr, &ac, &wr);
    out.mtime = ((uint64_t)wr.dwHighDateTime << 32) | wr.dwLowDateTime;
    out.attrs = GetFileAttributesW(path);
    out.path  = path;
    CloseHandle(h);
    return rd == sz.QuadPart;
}

bool Snapshot::cap_dir_files(const wchar_t* dir, const wchar_t* mask) {
    wchar_t pat[MAX_PATH];
    wsprintfW(pat, L"%s\\%s", dir, mask);
    WIN32_FIND_DATAW fd{};
    HANDLE h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return false;
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        wchar_t full[MAX_PATH];
        wsprintfW(full, L"%s\\%s", dir, fd.cFileName);
        Blob b{};
        if (read_all(full, b)) file_blobs_.push_back(std::move(b));
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    return true;
}

bool Snapshot::cap_reg_value(HKEY root, const wchar_t* subkey,
                             const wchar_t* value) {
    HKEY k = nullptr;
    if (RegOpenKeyExW(root, subkey, 0, KEY_READ|KEY_WOW64_64KEY, &k)
        != ERROR_SUCCESS) return false;
    DWORD type = 0, sz = 0;
    RegQueryValueExW(k, value, nullptr, &type, nullptr, &sz);
    Blob b{};
    b.bytes.resize(sz);
    RegQueryValueExW(k, value, nullptr, &type, b.bytes.data(), &sz);
    b.key   = std::wstring(L"HKLM\\") + subkey + L"\\?" + value;
    b.mtime = (uint64_t)type;
    RegCloseKey(k);
    reg_blobs_.push_back(std::move(b));
    return true;
}

bool Snapshot::cap_reg_subtree(HKEY root, const wchar_t* subkey) {
    HKEY k = nullptr;
    if (RegOpenKeyExW(root, subkey, 0, KEY_READ|KEY_WOW64_64KEY, &k)
        != ERROR_SUCCESS) return false;
    for (DWORD idx = 0;; ++idx) {
        wchar_t name[512]; DWORD nlen = 512;
        DWORD type = 0, sz = 0;
        LONG r = RegEnumValueW(k, idx, name, &nlen, nullptr, &type,
                               nullptr, &sz);
        if (r == ERROR_NO_MORE_ITEMS) break;
        if (r != ERROR_SUCCESS)      continue;
        Blob b{};
        b.bytes.resize(sz); nlen = 512;
        RegEnumValueW(k, idx, name, &nlen, nullptr, &type,
                      b.bytes.data(), &sz);
        b.key   = std::wstring(L"HKLM\\") + subkey + L"\\?" + name;
        b.mtime = type;
        reg_blobs_.push_back(std::move(b));
    }
    RegCloseKey(k);
    return true;
}

bool Snapshot::capture() {
    cap_dir_files(L"C:\\Windows\\Prefetch", L"*.pf");

    Blob amc{};
    if (read_all(L"C:\\Windows\\AppCompat\\Programs\\Amcache.hve", amc))
        file_blobs_.push_back(std::move(amc));

    cap_reg_value(HKEY_LOCAL_MACHINE,
        L"SYSTEM\\CurrentControlSet\\Control\\Session Manager\\AppCompatCache",
        L"AppCompatCache");

    cap_reg_subtree(HKEY_LOCAL_MACHINE,
        L"SYSTEM\\CurrentControlSet\\Services\\bam\\State\\UserSettings");
    cap_reg_subtree(HKEY_LOCAL_MACHINE,
        L"SYSTEM\\CurrentControlSet\\Services\\dam\\State\\UserSettings");
    cap_reg_subtree(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\UserAssist");

    HANDLE vol = CreateFileW(L"\\\\.\\C:", GENERIC_READ|GENERIC_WRITE,
        FILE_SHARE_READ|FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (vol != INVALID_HANDLE_VALUE) {
        USN_JOURNAL_DATA_V0 j{};
        DWORD ret = 0;
        DeviceIoControl(vol, FSCTL_QUERY_USN_JOURNAL, nullptr, 0,
                        &j, sizeof(j), &ret, nullptr);
        Blob b{};
        b.bytes.resize(sizeof(j));
        std::memcpy(b.bytes.data(), &j, sizeof(j));
        b.path = L"\\\\.\\C:#USN";
        file_blobs_.push_back(std::move(b));
        CloseHandle(vol);
    }
    return !file_blobs_.empty();
}

bool Snapshot::restore_file(const Blob& b) {
    if (b.path == L"\\\\.\\C:#USN") {
        HANDLE vol = CreateFileW(L"\\\\.\\C:", GENERIC_READ|GENERIC_WRITE,
            FILE_SHARE_READ|FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (vol == INVALID_HANDLE_VALUE) return false;
        auto* j = (const USN_JOURNAL_DATA_V0*)b.bytes.data();
        DELETE_USN_JOURNAL_DATA d{ j->UsnJournalID, USN_DELETE_FLAG_NOTIFY };
        DWORD ret = 0;
        DeviceIoControl(vol, FSCTL_DELETE_USN_JOURNAL, &d, sizeof(d),
                        nullptr, 0, &ret, nullptr);
        CREATE_USN_JOURNAL_DATA c{ j->MaximumSize, j->AllocationDelta };
        DeviceIoControl(vol, FSCTL_CREATE_USN_JOURNAL, &c, sizeof(c),
                        nullptr, 0, &ret, nullptr);
        CloseHandle(vol);
        return true;
    }
    enable_backup_priv();
    HANDLE h = CreateFileW(b.path.c_str(),
        GENERIC_WRITE|FILE_WRITE_ATTRIBUTES,
        FILE_SHARE_READ, nullptr, CREATE_ALWAYS,
        FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD wr = 0;
    WriteFile(h, b.bytes.data(), (DWORD)b.bytes.size(), &wr, nullptr);
    FILETIME wt{ (DWORD)(b.mtime & 0xFFFFFFFF), (DWORD)(b.mtime >> 32) };
    SetFileTime(h, &wt, &wt, &wt);
    CloseHandle(h);
    SetFileAttributesW(b.path.c_str(), b.attrs);
    return true;
}

bool Snapshot::restore_reg(const Blob& b) {
    auto q = b.key.find(L"\\?");
    if (q == std::wstring::npos) return false;
    std::wstring full = b.key.substr(0, q);
    std::wstring val  = b.key.substr(q + 2);
    if (full.rfind(L"HKLM\\", 0) != 0) return false;
    HKEY k = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, full.c_str() + 5, 0,
        KEY_SET_VALUE|KEY_WOW64_64KEY, &k) != ERROR_SUCCESS) return false;
    RegSetValueExW(k, val.c_str(), 0, (DWORD)b.mtime,
                   b.bytes.data(), (DWORD)b.bytes.size());
    RegCloseKey(k);
    return true;
}

bool Snapshot::restore() {
    bool ok = true;
    for (auto& b : file_blobs_) ok &= restore_file(b);
    for (auto& b : reg_blobs_)  ok &= restore_reg(b);
    return ok;
}

size_t Snapshot::byte_count() const {
    size_t n = 0;
    for (auto& b : file_blobs_) n += b.bytes.size() + b.path.size()*2 + 32;
    for (auto& b : reg_blobs_)  n += b.bytes.size() + b.key.size()*2  + 32;
    return n;
}

} // namespace fs_snap
