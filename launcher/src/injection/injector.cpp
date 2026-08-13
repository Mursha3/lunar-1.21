#include "injector.hpp"
#include "process_finder.hpp"
#include "debug_log.hpp"
#include <tlhelp32.h>
#include <cstring>

HANDLE      Injector::shared_mapping = nullptr;
SharedState* Injector::shared_view   = nullptr;

// --- PE structures for manual mapping ---
#pragma pack(push, 1)
struct PE_RELOC_BLOCK {
    DWORD VirtualAddress;
    DWORD SizeOfBlock;
};
#pragma pack(pop)

DWORD Injector::find_best_thread(DWORD pid) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;

    THREADENTRY32 te;
    te.dwSize = sizeof(te);
    DWORD best_tid = 0;

    if (Thread32First(snap, &te)) {
        do {
            if (te.th32OwnerProcessID == pid) {
                best_tid = te.th32ThreadID;
                break;
            }
        } while (Thread32Next(snap, &te));
    }

    CloseHandle(snap);
    return best_tid;
}

bool Injector::create_shared_memory(DWORD pid, DWORD launcher_pid) {
    char name[64];
    wsprintfA(name, "Local\\ChronosShared_PID%u", pid);

    shared_mapping = CreateFileMappingA(
        INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE,
        0, sizeof(SharedState), name
    );
    if (!shared_mapping) {
        DebugLog::log("shared_mem: CreateFileMapping FAILED err=%u", GetLastError());
        return false;
    }

    shared_view = static_cast<SharedState*>(
        MapViewOfFile(shared_mapping, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(SharedState))
    );
    if (!shared_view) {
        DebugLog::log("shared_mem: MapViewOfFile FAILED err=%u", GetLastError());
        CloseHandle(shared_mapping);
        shared_mapping = nullptr;
        return false;
    }

    memset(shared_view, 0, sizeof(SharedState));
    shared_view->magic              = 0xC4520005;
    shared_view->esp_enabled        = true;
    shared_view->reach_enabled      = true;
    shared_view->triggerbot_enabled  = false;
    shared_view->reach_distance     = 3.5f;
    shared_view->triggerbot_cps     = 10;
    shared_view->triggerbot_delay_ms = 80;
    shared_view->streamproof_mode   = false;
    shared_view->launcher_pid       = launcher_pid;
    shared_view->target_pid         = pid;

    DebugLog::log("shared_mem: OK name=%s", name);
    return true;
}

// --- Manual DLL Mapper ---
static bool map_sections(HANDLE proc, LPVOID remote_base, const uint8_t* dll,
                         const IMAGE_NT_HEADERS* nt) {
    // Write PE headers
    SIZE_T written = 0;
    DWORD headers_size = nt->OptionalHeader.SizeOfHeaders;
    if (!WriteProcessMemory(proc, remote_base, dll, headers_size, &written)) {
        DebugLog::log("map: WriteProcessMemory headers FAILED err=%u", GetLastError());
        return false;
    }
    DebugLog::log("map: headers written (%u bytes)", headers_size);

    // Write each section
    auto section = IMAGE_FIRST_SECTION(nt);
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        if (section[i].SizeOfRawData == 0) continue;

        LPVOID dest = reinterpret_cast<BYTE*>(remote_base) + section[i].VirtualAddress;
        const uint8_t* src = dll + section[i].PointerToRawData;
        DWORD sz = section[i].SizeOfRawData;

        if (!WriteProcessMemory(proc, dest, src, sz, &written)) {
            DebugLog::log("map: section %d write FAILED at VA=0x%X err=%u",
                         i, section[i].VirtualAddress, GetLastError());
            return false;
        }

        char name[9] = {};
        memcpy(name, section[i].Name, 8);
        DebugLog::log("map: section %s -> VA=0x%X size=0x%X", name,
                     section[i].VirtualAddress, sz);
    }
    return true;
}

static bool apply_relocations(HANDLE proc, LPVOID remote_base, const uint8_t* dll,
                               const IMAGE_NT_HEADERS* nt) {
    ULONGLONG preferred_base = nt->OptionalHeader.ImageBase;
    LONGLONG delta = reinterpret_cast<ULONGLONG>(remote_base) - preferred_base;

    if (delta == 0) {
        DebugLog::log("reloc: delta=0, no relocations needed");
        return true;
    }
    DebugLog::log("reloc: preferred=0x%llX actual=%p delta=0x%llX",
                 preferred_base, remote_base, delta);

    // Find relocation directory
    DWORD reloc_rva = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress;
    DWORD reloc_size = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].Size;

    if (reloc_rva == 0 || reloc_size == 0) {
        DebugLog::log("reloc: no relocation directory");
        return true;
    }

    // Find the section containing relocations to get file offset
    auto section = IMAGE_FIRST_SECTION(nt);
    const uint8_t* reloc_data = nullptr;
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        if (reloc_rva >= section[i].VirtualAddress &&
            reloc_rva < section[i].VirtualAddress + section[i].SizeOfRawData) {
            reloc_data = dll + section[i].PointerToRawData +
                        (reloc_rva - section[i].VirtualAddress);
            break;
        }
    }

    if (!reloc_data) {
        DebugLog::log("reloc: could not find reloc section data");
        return false;
    }

    int total_fixups = 0;
    DWORD processed = 0;

    while (processed < reloc_size) {
        auto block = reinterpret_cast<const PE_RELOC_BLOCK*>(reloc_data + processed);
        if (block->SizeOfBlock == 0) break;

        DWORD num_entries = (block->SizeOfBlock - sizeof(PE_RELOC_BLOCK)) / sizeof(WORD);
        auto entries = reinterpret_cast<const WORD*>(reloc_data + processed + sizeof(PE_RELOC_BLOCK));

        for (DWORD j = 0; j < num_entries; j++) {
            WORD type   = entries[j] >> 12;
            WORD offset = entries[j] & 0xFFF;

            if (type == 0) continue;  // IMAGE_REL_BASED_ABSOLUTE (padding)

            LPVOID fixup_addr = reinterpret_cast<BYTE*>(remote_base) + block->VirtualAddress + offset;

            if (type == 10) {  // IMAGE_REL_BASED_DIR64
                ULONGLONG original = 0;
                SIZE_T bytes_read = 0;
                if (!ReadProcessMemory(proc, fixup_addr, &original, 8, &bytes_read)) {
                    DebugLog::log("reloc: ReadProcessMemory FAILED at %p err=%u", fixup_addr, GetLastError());
                    return false;
                }
                ULONGLONG fixed = original + delta;
                SIZE_T bytes_written = 0;
                if (!WriteProcessMemory(proc, fixup_addr, &fixed, 8, &bytes_written)) {
                    DebugLog::log("reloc: WriteProcessMemory FAILED at %p err=%u", fixup_addr, GetLastError());
                    return false;
                }
                total_fixups++;
            } else if (type == 3) {  // IMAGE_REL_BASED_HIGHLOW (32-bit, rare on x64)
                DWORD original = 0;
                ReadProcessMemory(proc, fixup_addr, &original, 4, nullptr);
                DWORD fixed = original + static_cast<DWORD>(delta);
                WriteProcessMemory(proc, fixup_addr, &fixed, 4, nullptr);
                total_fixups++;
            }
        }
        processed += block->SizeOfBlock;
    }

    DebugLog::log("reloc: applied %d fixups", total_fixups);
    return true;
}

static bool set_section_protections(HANDLE proc, LPVOID remote_base,
                                     const IMAGE_NT_HEADERS* nt) {
    auto section = IMAGE_FIRST_SECTION(nt);
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        DWORD protect = PAGE_READONLY;
        DWORD chars = section[i].Characteristics;

        bool exec  = (chars & IMAGE_SCN_MEM_EXECUTE) != 0;
        bool read  = (chars & IMAGE_SCN_MEM_READ) != 0;
        bool write = (chars & IMAGE_SCN_MEM_WRITE) != 0;

        if (exec && write)      protect = PAGE_EXECUTE_READWRITE;
        else if (exec && read)  protect = PAGE_EXECUTE_READ;
        else if (exec)          protect = PAGE_EXECUTE;
        else if (write)         protect = PAGE_READWRITE;
        else if (read)          protect = PAGE_READONLY;

        DWORD old_protect = 0;
        DWORD section_size = section[i].Misc.VirtualSize;
        if (section_size == 0) section_size = section[i].SizeOfRawData;

        LPVOID addr = reinterpret_cast<BYTE*>(remote_base) + section[i].VirtualAddress;
        VirtualProtectEx(proc, addr, section_size, protect, &old_protect);
    }
    return true;
}

bool Injector::inject(DWORD pid, const uint8_t* dll_image, size_t dll_size) {
    DebugLog::log("inject: START pid=%u dll_size=%zu", pid, dll_size);

    // Parse PE
    if (dll_size < sizeof(IMAGE_DOS_HEADER)) {
        DebugLog::log("inject: dll too small");
        return false;
    }

    auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(dll_image);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) {
        DebugLog::log("inject: invalid DOS signature 0x%X", dos->e_magic);
        return false;
    }

    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(dll_image + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) {
        DebugLog::log("inject: invalid PE signature");
        return false;
    }

    DWORD image_size = nt->OptionalHeader.SizeOfImage;
    DWORD entry_rva  = nt->OptionalHeader.AddressOfEntryPoint;

    DebugLog::log("inject: PE parsed — ImageSize=0x%X EntryRVA=0x%X ImageBase=0x%llX",
                 image_size, entry_rva, nt->OptionalHeader.ImageBase);

    // Create shared memory
    if (!create_shared_memory(pid, GetCurrentProcessId())) {
        DebugLog::log("inject: create_shared_memory FAILED");
        return false;
    }

    // Open target process
    HANDLE proc = ProcessFinder::open_for_injection(pid);
    if (!proc) {
        DebugLog::log("inject: OpenProcess FAILED err=%u", GetLastError());
        return false;
    }
    DebugLog::log("inject: OpenProcess OK");

    // Allocate full image in target
    LPVOID remote_base = VirtualAllocEx(proc, nullptr, image_size,
                                         MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remote_base) {
        DebugLog::log("inject: VirtualAllocEx FAILED (size=0x%X) err=%u", image_size, GetLastError());
        CloseHandle(proc);
        return false;
    }
    DebugLog::log("inject: VirtualAllocEx OK remote_base=%p image_size=0x%X", remote_base, image_size);

    // Map sections
    if (!map_sections(proc, remote_base, dll_image, nt)) {
        DebugLog::log("inject: map_sections FAILED");
        VirtualFreeEx(proc, remote_base, 0, MEM_RELEASE);
        CloseHandle(proc);
        return false;
    }

    // Apply base relocations
    if (!apply_relocations(proc, remote_base, dll_image, nt)) {
        DebugLog::log("inject: apply_relocations FAILED");
        VirtualFreeEx(proc, remote_base, 0, MEM_RELEASE);
        CloseHandle(proc);
        return false;
    }

    // Set proper memory protections per section
    set_section_protections(proc, remote_base, nt);
    DebugLog::log("inject: section protections set");

    // CreateRemoteThread to call entry point (avoids deadlock from thread hijack)
    LPVOID entry_addr = reinterpret_cast<BYTE*>(remote_base) + entry_rva;
    DebugLog::log("inject: entry_addr=%p (base=%p + rva=0x%X)", entry_addr, remote_base, entry_rva);

    DWORD remote_tid = 0;
    HANDLE remote_thread = CreateRemoteThread(
        proc, nullptr, 0,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(entry_addr),
        nullptr, 0, &remote_tid
    );

    if (!remote_thread) {
        DebugLog::log("inject: CreateRemoteThread FAILED err=%u", GetLastError());
        VirtualFreeEx(proc, remote_base, 0, MEM_RELEASE);
        CloseHandle(proc);
        return false;
    }
    DebugLog::log("inject: CreateRemoteThread OK, TID=%u, waiting...", remote_tid);

    // Wait for the remote thread to signal completion via shared memory
    bool completed = wait_for_completion(pid, 15000);
    DebugLog::log("inject: wait_for_completion = %s", completed ? "TRUE" : "FALSE");

    if (!completed && shared_view) {
        DebugLog::log("inject: magic=0x%X injection_complete=%d debug_stage=%u",
                      shared_view->magic, shared_view->injection_complete,
                      shared_view->debug_stage);

        // Check if thread is still alive
        DWORD exit_code = 0;
        GetExitCodeThread(remote_thread, &exit_code);
        DebugLog::log("inject: remote thread exit_code=0x%X (STILL_ACTIVE=0x103)",
                      exit_code);
        // exit_code meaning: 0=success, 1=ApiResolver fail, 2=MemMgr fail,
        // 4=AntiDetect fail, 5=JNI fail, 6=ClassResolver fail,
        // 9=UnloadHandler fail, 12=OpenGL hook fail
    }

    CloseHandle(remote_thread);
    // NOTE: do NOT free remote_base — the module lives there
    CloseHandle(proc);

    return completed;
}

bool Injector::wait_for_completion(DWORD pid, int timeout_ms) {
    (void)pid;
    if (!shared_view) return false;

    DWORD start = GetTickCount();
    while (GetTickCount() - start < static_cast<DWORD>(timeout_ms)) {
        if (shared_view->injection_complete) return true;
        Sleep(50);
    }
    return false;
}

void Injector::request_unload(DWORD pid) {
    (void)pid;
    if (shared_view) {
        shared_view->unload_requested = true;
    }
}

bool Injector::wait_for_unload(DWORD pid, int timeout_ms) {
    (void)pid;
    if (!shared_view) return true;

    DWORD start = GetTickCount();
    while (GetTickCount() - start < static_cast<DWORD>(timeout_ms)) {
        if (shared_view->unload_complete) return true;
        Sleep(50);
    }
    return false;
}

void Injector::cleanup_shared_memory(DWORD pid) {
    (void)pid;
    if (shared_view) {
        UnmapViewOfFile(shared_view);
        shared_view = nullptr;
    }
    if (shared_mapping) {
        CloseHandle(shared_mapping);
        shared_mapping = nullptr;
    }
}
