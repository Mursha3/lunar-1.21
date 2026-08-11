// ============================================================
// nt.hpp — thin ntdll surface. No <windows.h> pollution.
// Used by both the loader (for remote-process ops) and payload.
// ============================================================
#pragma once
#include <cstdint>
#include <cstddef>

// *ntdll exports past Win10 22H2 are undocumented; pin critical ones by
// GetProcAddress at startup rather than trusting the import table.*

using NTSTATUS = long;
constexpr NTSTATUS STATUS_SUCCESS = 0;

struct UNICODE_STRING { uint16_t Length, MaxLen; wchar_t* Buffer; };
struct CLIENT_ID      { void* UniqueProcess; void* UniqueThread; };
struct OBJECT_ATTRIBUTES {
    uint32_t Length; void* RootDirectory; UNICODE_STRING* ObjectName;
    uint32_t Attributes; void* SecurityDescriptor; void* SecurityQoS;
};

extern "C" {
    NTSTATUS __stdcall NtAllocateVirtualMemory(void*, void**, uintptr_t, size_t*, uint32_t, uint32_t);
    NTSTATUS __stdcall NtProtectVirtualMemory (void*, void**, size_t*, uint32_t, uint32_t*);
    NTSTATUS __stdcall NtWriteVirtualMemory   (void*, void*, const void*, size_t, size_t*);
    NTSTATUS __stdcall NtReadVirtualMemory    (void*, const void*, void*, size_t, size_t*);
    NTSTATUS __stdcall NtFreeVirtualMemory    (void*, void**, size_t*, uint32_t);
    NTSTATUS __stdcall NtCreateThreadEx(void**, uint32_t, OBJECT_ATTRIBUTES*, void*,
                                        void*, void*, uint32_t, size_t, size_t, size_t, void*);
    NTSTATUS __stdcall NtOpenProcess(void**, uint32_t, OBJECT_ATTRIBUTES*, CLIENT_ID*);
    NTSTATUS __stdcall NtClose(void*);
    NTSTATUS __stdcall NtQuerySystemInformation(uint32_t, void*, uint32_t, uint32_t*);
    NTSTATUS __stdcall NtQueryInformationProcess(void*, uint32_t, void*, uint32_t, uint32_t*);
}

constexpr uint32_t MEM_COMMIT   = 0x1000;
constexpr uint32_t MEM_RESERVE  = 0x2000;
constexpr uint32_t MEM_RELEASE  = 0x8000;
constexpr uint32_t PAGE_RW      = 0x04;
constexpr uint32_t PAGE_RX      = 0x20;
constexpr uint32_t PAGE_RWX     = 0x40;
constexpr uint32_t PAGE_R       = 0x02;
constexpr uint32_t PROC_ALL     = 0x1FFFFF;

struct SYSTEM_PROCESS_INFO {
    uint32_t NextEntryOffset; uint32_t NumberOfThreads;
    uint8_t  Reserved1[48];   UNICODE_STRING ImageName;
    int32_t  BasePriority;    void* UniqueProcessId; void* InheritedFromUniqueProcessId;
};

inline uint32_t find_pid(const wchar_t* image) noexcept {
    uint32_t sz = 0x10000;
    void*    buf = nullptr;
    size_t   rsv = sz;
    NtAllocateVirtualMemory((void*)-1, &buf, 0, &rsv, MEM_COMMIT|MEM_RESERVE, PAGE_RW);
    for (;;) {
        uint32_t need = 0;
        auto st = NtQuerySystemInformation(5 /*SystemProcessInformation*/, buf, sz, &need);
        if (st == STATUS_SUCCESS) break;
        NtFreeVirtualMemory((void*)-1, &buf, &rsv, MEM_RELEASE);
        sz = need + 0x2000; rsv = sz; buf = nullptr;
        NtAllocateVirtualMemory((void*)-1, &buf, 0, &rsv, MEM_COMMIT|MEM_RESERVE, PAGE_RW);
    }
    uint32_t pid = 0;
    auto* p = (SYSTEM_PROCESS_INFO*)buf;
    while (p->NextEntryOffset) {
        if (p->ImageName.Buffer) {
            const wchar_t* a = p->ImageName.Buffer; const wchar_t* b = image;
            while (*a && *b && (*a|0x20) == (*b|0x20)) { ++a; ++b; }
            if (!*a && !*b) { pid = (uint32_t)(uintptr_t)p->UniqueProcessId; break; }
        }
        p = (SYSTEM_PROCESS_INFO*)((uint8_t*)p + p->NextEntryOffset);
    }
    NtFreeVirtualMemory((void*)-1, &buf, &rsv, MEM_RELEASE);
    return pid;
}
