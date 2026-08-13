#include "api_resolver.hpp"

#ifdef _MSC_VER
extern "C" unsigned __int64 __readgsqword(unsigned long);
#pragma intrinsic(__readgsqword)
#endif

struct UNICODE_STRING_PEB {
    uint16_t Length;
    uint16_t MaximumLength;
    wchar_t* Buffer;
};

struct LDR_DATA_TABLE_ENTRY {
    void* InLoadOrderLinks[2];
    void* InMemoryOrderLinks[2];
    void* InInitializationOrderLinks[2];
    void* DllBase;
    void* EntryPoint;
    uint32_t SizeOfImage;
    uint32_t pad0;
    UNICODE_STRING_PEB FullDllName;
    UNICODE_STRING_PEB BaseDllName;
};

struct PEB_LDR_DATA {
    uint32_t Length;
    uint8_t  Initialized;
    uint8_t  pad0[3];
    void*    SsHandle;
    void*    InLoadOrderModuleList[2];
};

struct PEB_PARTIAL {
    uint8_t  InheritedAddressSpace;
    uint8_t  ReadImageFileExecOptions;
    uint8_t  BeingDebugged;
    uint8_t  BitField;
    uint8_t  pad0[4];
    void*    Mutant;
    void*    ImageBaseAddress;
    PEB_LDR_DATA* Ldr;
};

struct IMAGE_DOS_HEADER {
    uint16_t e_magic;
    uint16_t e_cblp;
    uint16_t e_cp;
    uint16_t e_crlc;
    uint16_t e_cparhdr;
    uint16_t e_minalloc;
    uint16_t e_maxalloc;
    uint16_t e_ss;
    uint16_t e_sp;
    uint16_t e_csum;
    uint16_t e_ip;
    uint16_t e_cs;
    uint16_t e_lfarlc;
    uint16_t e_ovno;
    uint16_t e_res[4];
    uint16_t e_oemid;
    uint16_t e_oeminfo;
    uint16_t e_res2[10];
    int32_t  e_lfanew;
};

struct IMAGE_FILE_HEADER {
    uint16_t Machine;
    uint16_t NumberOfSections;
    uint32_t TimeDateStamp;
    uint32_t PointerToSymbolTable;
    uint32_t NumberOfSymbols;
    uint16_t SizeOfOptionalHeader;
    uint16_t Characteristics;
};

struct IMAGE_DATA_DIRECTORY {
    uint32_t VirtualAddress;
    uint32_t Size;
};

struct IMAGE_OPTIONAL_HEADER64 {
    uint16_t Magic;
    uint8_t  MajorLinkerVersion;
    uint8_t  MinorLinkerVersion;
    uint32_t SizeOfCode;
    uint32_t SizeOfInitializedData;
    uint32_t SizeOfUninitializedData;
    uint32_t AddressOfEntryPoint;
    uint32_t BaseOfCode;
    uint64_t ImageBase;
    uint32_t SectionAlignment;
    uint32_t FileAlignment;
    uint16_t MajorOperatingSystemVersion;
    uint16_t MinorOperatingSystemVersion;
    uint16_t MajorImageVersion;
    uint16_t MinorImageVersion;
    uint16_t MajorSubsystemVersion;
    uint16_t MinorSubsystemVersion;
    uint32_t Win32VersionValue;
    uint32_t SizeOfImage;
    uint32_t SizeOfHeaders;
    uint32_t CheckSum;
    uint16_t Subsystem;
    uint16_t DllCharacteristics;
    uint64_t SizeOfStackReserve;
    uint64_t SizeOfStackCommit;
    uint64_t SizeOfHeapReserve;
    uint64_t SizeOfHeapCommit;
    uint32_t LoaderFlags;
    uint32_t NumberOfRvaAndSizes;
    IMAGE_DATA_DIRECTORY DataDirectory[16];
};

struct IMAGE_NT_HEADERS64 {
    uint32_t Signature;
    IMAGE_FILE_HEADER FileHeader;
    IMAGE_OPTIONAL_HEADER64 OptionalHeader;
};

struct IMAGE_EXPORT_DIRECTORY {
    uint32_t Characteristics;
    uint32_t TimeDateStamp;
    uint16_t MajorVersion;
    uint16_t MinorVersion;
    uint32_t Name;
    uint32_t Base;
    uint32_t NumberOfFunctions;
    uint32_t NumberOfNames;
    uint32_t AddressOfFunctions;
    uint32_t AddressOfNames;
    uint32_t AddressOfNameOrdinals;
};

ResolvedAPI ApiResolver::api = {};

void* ApiResolver::get_peb() {
    void* peb;
    #ifdef _MSC_VER
    peb = reinterpret_cast<void*>(__readgsqword(0x60));
    #else
    __asm__ volatile("mov %%gs:0x60, %0" : "=r"(peb));
    #endif
    return peb;
}

static uint32_t hash_unicode_lower(const wchar_t* str, int len) {
    uint32_t hash = 5381;
    for (int i = 0; i < len; ++i) {
        wchar_t c = str[i];
        if (c >= L'A' && c <= L'Z') c += 32;
        hash = ((hash << 5) + hash) + static_cast<uint8_t>(c);
    }
    return hash;
}

void* ApiResolver::resolve_module(uint32_t name_hash) {
    auto peb = static_cast<PEB_PARTIAL*>(get_peb());
    auto ldr = peb->Ldr;
    auto head = ldr->InLoadOrderModuleList[0];
    auto current = head;

    do {
        auto entry = static_cast<LDR_DATA_TABLE_ENTRY*>(current);
        if (entry->BaseDllName.Buffer && entry->BaseDllName.Length > 0) {
            int char_count = entry->BaseDllName.Length / 2;
            uint32_t h = hash_unicode_lower(entry->BaseDllName.Buffer, char_count);
            if (h == name_hash) {
                return entry->DllBase;
            }
        }
        current = static_cast<LDR_DATA_TABLE_ENTRY*>(current)->InLoadOrderLinks[0];
    } while (current != head);

    return nullptr;
}

void* ApiResolver::resolve_export(void* module_base, uint32_t func_hash) {
    if (!module_base) return nullptr;

    auto base = static_cast<uint8_t*>(module_base);
    auto dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != 0x5A4D) return nullptr;

    auto nt = reinterpret_cast<IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    if (nt->Signature != 0x00004550) return nullptr;

    auto& export_dir_entry = nt->OptionalHeader.DataDirectory[0];
    if (export_dir_entry.VirtualAddress == 0 || export_dir_entry.Size == 0) return nullptr;

    auto export_dir = reinterpret_cast<IMAGE_EXPORT_DIRECTORY*>(base + export_dir_entry.VirtualAddress);
    auto names = reinterpret_cast<uint32_t*>(base + export_dir->AddressOfNames);
    auto ordinals = reinterpret_cast<uint16_t*>(base + export_dir->AddressOfNameOrdinals);
    auto functions = reinterpret_cast<uint32_t*>(base + export_dir->AddressOfFunctions);

    for (uint32_t i = 0; i < export_dir->NumberOfNames; ++i) {
        auto name = reinterpret_cast<const char*>(base + names[i]);
        if (djb2(name) == func_hash) {
            uint16_t ordinal = ordinals[i];
            uint32_t rva = functions[ordinal];
            return base + rva;
        }
    }

    return nullptr;
}

void ApiResolver::resolve_gl_extensions() {
    if (!api.wgl_get_proc_address) return;

    api.gl_create_shader = reinterpret_cast<fn_glCreateShader>(api.wgl_get_proc_address("glCreateShader"));
    api.gl_shader_source = reinterpret_cast<fn_glShaderSource>(api.wgl_get_proc_address("glShaderSource"));
    api.gl_compile_shader = reinterpret_cast<fn_glCompileShader>(api.wgl_get_proc_address("glCompileShader"));
    api.gl_create_program = reinterpret_cast<fn_glCreateProgram>(api.wgl_get_proc_address("glCreateProgram"));
    api.gl_attach_shader = reinterpret_cast<fn_glAttachShader>(api.wgl_get_proc_address("glAttachShader"));
    api.gl_link_program = reinterpret_cast<fn_glLinkProgram>(api.wgl_get_proc_address("glLinkProgram"));
    api.gl_use_program = reinterpret_cast<fn_glUseProgram>(api.wgl_get_proc_address("glUseProgram"));
    api.gl_get_uniform_location = reinterpret_cast<fn_glGetUniformLocation>(api.wgl_get_proc_address("glGetUniformLocation"));
    api.gl_uniform_matrix4fv = reinterpret_cast<fn_glUniformMatrix4fv>(api.wgl_get_proc_address("glUniformMatrix4fv"));
    api.gl_uniform4f = reinterpret_cast<fn_glUniform4f>(api.wgl_get_proc_address("glUniform4f"));
    api.gl_delete_shader = reinterpret_cast<fn_glDeleteShader>(api.wgl_get_proc_address("glDeleteShader"));
    api.gl_delete_program = reinterpret_cast<fn_glDeleteProgram>(api.wgl_get_proc_address("glDeleteProgram"));
    api.gl_get_shaderiv = reinterpret_cast<fn_glGetShaderiv>(api.wgl_get_proc_address("glGetShaderiv"));
    api.gl_gen_buffers = reinterpret_cast<fn_glGenBuffers>(api.wgl_get_proc_address("glGenBuffers"));
    api.gl_bind_buffer = reinterpret_cast<fn_glBindBuffer>(api.wgl_get_proc_address("glBindBuffer"));
    api.gl_buffer_data = reinterpret_cast<fn_glBufferData>(api.wgl_get_proc_address("glBufferData"));
    api.gl_gen_vertex_arrays = reinterpret_cast<fn_glGenVertexArrays>(api.wgl_get_proc_address("glGenVertexArrays"));
    api.gl_bind_vertex_array = reinterpret_cast<fn_glBindVertexArray>(api.wgl_get_proc_address("glBindVertexArray"));
    api.gl_vertex_attrib_pointer = reinterpret_cast<fn_glVertexAttribPointer>(api.wgl_get_proc_address("glVertexAttribPointer"));
    api.gl_enable_vertex_attrib_array = reinterpret_cast<fn_glEnableVertexAttribArray>(api.wgl_get_proc_address("glEnableVertexAttribArray"));
    api.gl_delete_buffers = reinterpret_cast<fn_glDeleteBuffers>(api.wgl_get_proc_address("glDeleteBuffers"));
    api.gl_delete_vertex_arrays = reinterpret_cast<fn_glDeleteVertexArrays>(api.wgl_get_proc_address("glDeleteVertexArrays"));
    api.gl_draw_arrays = reinterpret_cast<fn_glDrawArrays>(api.wgl_get_proc_address("glDrawArrays"));
}

bool ApiResolver::initialize() {
    memset(&api, 0, sizeof(api));

    api.kernel32_base  = resolve_module(HASH_KERNEL32_DLL);
    if (!api.kernel32_base) return false;

    api.virtual_alloc           = reinterpret_cast<fn_VirtualAlloc>(resolve_export(api.kernel32_base, HASH_VIRTUALALLOC));
    api.virtual_free            = reinterpret_cast<fn_VirtualFree>(resolve_export(api.kernel32_base, HASH_VIRTUALFREE));
    api.virtual_protect         = reinterpret_cast<fn_VirtualProtect>(resolve_export(api.kernel32_base, HASH_VIRTUALPROTECT));
    api.get_proc_address        = reinterpret_cast<fn_GetProcAddress>(resolve_export(api.kernel32_base, HASH_GETPROCADDRESS));
    api.load_library_a          = reinterpret_cast<fn_LoadLibraryA>(resolve_export(api.kernel32_base, HASH_LOADLIBRARYA));
    api.get_module_handle_a     = reinterpret_cast<fn_GetModuleHandleA>(resolve_export(api.kernel32_base, HASH_GETMODULEHANDLEA));
    api.get_tick_count          = reinterpret_cast<fn_GetTickCount>(resolve_export(api.kernel32_base, HASH_GETTICKCOUNT));
    api.sleep                   = reinterpret_cast<fn_Sleep>(resolve_export(api.kernel32_base, HASH_SLEEP));
    api.get_current_process_id  = reinterpret_cast<fn_GetCurrentProcessId>(resolve_export(api.kernel32_base, HASH_GETCURRENTPROCESSID));
    api.get_current_process     = reinterpret_cast<fn_GetCurrentProcess>(resolve_export(api.kernel32_base, HASH_GETCURRENTPROCESS));
    api.open_file_mapping_a     = reinterpret_cast<fn_OpenFileMappingA>(resolve_export(api.kernel32_base, HASH_OPENFILEMAPPINGA));
    api.map_view_of_file        = reinterpret_cast<fn_MapViewOfFile>(resolve_export(api.kernel32_base, HASH_MAPVIEWOFFILE));
    api.unmap_view_of_file      = reinterpret_cast<fn_UnmapViewOfFile>(resolve_export(api.kernel32_base, HASH_UNMAPVIEWOFFILE));
    api.close_handle            = reinterpret_cast<fn_CloseHandle>(resolve_export(api.kernel32_base, HASH_CLOSEHANDLE));
    api.get_last_error          = reinterpret_cast<fn_GetLastError>(resolve_export(api.kernel32_base, HASH_GETLASTERROR));
    api.open_process            = reinterpret_cast<fn_OpenProcess>(resolve_export(api.kernel32_base, HASH_OPENPROCESS));
    api.flush_instruction_cache = reinterpret_cast<fn_FlushInstructionCache>(resolve_export(api.kernel32_base, HASH_FLUSHINSTRUCTIONCACHE));

    if (!api.virtual_alloc || !api.virtual_protect || !api.get_tick_count) return false;

    api.user32_base = resolve_module(HASH_USER32_DLL);
    if (!api.user32_base) {
        api.user32_base = api.load_library_a("user32.dll");
    }
    if (api.user32_base) {
        api.mouse_event_fn      = reinterpret_cast<fn_mouse_event>(resolve_export(api.user32_base, HASH_MOUSE_EVENT));
        api.send_input          = reinterpret_cast<fn_SendInput>(resolve_export(api.user32_base, HASH_SENDINPUT));
        api.get_async_key_state = reinterpret_cast<fn_GetAsyncKeyState>(resolve_export(api.user32_base, HASH_GETASYNCKEYSTATE));
        api.find_window_a       = reinterpret_cast<fn_FindWindowA>(resolve_export(api.user32_base, HASH_FINDWINDOWA));
        api.enum_windows        = reinterpret_cast<fn_EnumWindows>(resolve_export(api.user32_base, HASH_ENUMWINDOWS));
        api.get_window_text_a   = reinterpret_cast<fn_GetWindowTextA>(resolve_export(api.user32_base, HASH_GETWINDOWTEXTA));
        api.get_class_name_a    = reinterpret_cast<fn_GetClassNameA>(resolve_export(api.user32_base, HASH_GETCLASSNAMEA));
        api.get_foreground_window = reinterpret_cast<fn_GetForegroundWindow>(resolve_export(api.user32_base, HASH_GETFOREGROUNDWINDOW));
    }

    api.opengl32_base = resolve_module(HASH_OPENGL32_DLL);
    if (!api.opengl32_base) {
        api.opengl32_base = api.load_library_a("opengl32.dll");
    }
    if (api.opengl32_base) {
        api.wgl_swap_buffers       = reinterpret_cast<fn_wglSwapBuffers>(resolve_export(api.opengl32_base, HASH_WGLSWAPBUFFERS));
        api.wgl_get_current_context = reinterpret_cast<fn_wglGetCurrentContext>(resolve_export(api.opengl32_base, HASH_WGLGETCURRENTCONTEXT));
        api.wgl_get_proc_address   = reinterpret_cast<fn_wglGetProcAddress>(resolve_export(api.opengl32_base, HASH_WGLGETPROCADDRESS));
        api.gl_get_floatv          = reinterpret_cast<fn_glGetFloatv>(resolve_export(api.opengl32_base, HASH_GLGETFLOATV));
        api.gl_get_integerv        = reinterpret_cast<fn_glGetIntegerv>(resolve_export(api.opengl32_base, HASH_GLGETINTEGERV));
        api.gl_get_error           = reinterpret_cast<fn_glGetError>(resolve_export(api.opengl32_base, HASH_GLGETERROR));
        api.gl_disable             = reinterpret_cast<fn_glDisable>(resolve_export(api.opengl32_base, HASH_GLDISABLE));
        api.gl_enable              = reinterpret_cast<fn_glEnable>(resolve_export(api.opengl32_base, HASH_GLENABLE));
        api.gl_begin               = reinterpret_cast<fn_glBegin>(resolve_export(api.opengl32_base, HASH_GLBEGIN));
        api.gl_end                 = reinterpret_cast<fn_glEnd>(resolve_export(api.opengl32_base, HASH_GLEND));
        api.gl_vertex2f            = reinterpret_cast<fn_glVertex2f>(resolve_export(api.opengl32_base, HASH_GLVERTEX2F));
        api.gl_vertex3f            = reinterpret_cast<fn_glVertex3f>(resolve_export(api.opengl32_base, HASH_GLVERTEX3F));
        api.gl_color4f             = reinterpret_cast<fn_glColor4f>(resolve_export(api.opengl32_base, HASH_GLCOLOR4F));
        api.gl_push_matrix         = reinterpret_cast<fn_glPushMatrix>(resolve_export(api.opengl32_base, HASH_GLPUSHMATRIX));
        api.gl_pop_matrix          = reinterpret_cast<fn_glPopMatrix>(resolve_export(api.opengl32_base, HASH_GLPOPMATRIX));
        api.gl_push_attrib         = reinterpret_cast<fn_glPushAttrib>(resolve_export(api.opengl32_base, HASH_GLPUSHATTRIB));
        api.gl_pop_attrib          = reinterpret_cast<fn_glPopAttrib>(resolve_export(api.opengl32_base, HASH_GLPOPATTRIB));
        api.gl_line_width          = reinterpret_cast<fn_glLineWidth>(resolve_export(api.opengl32_base, HASH_GLLINEWIDTH));
        api.gl_viewport            = reinterpret_cast<fn_glViewport>(resolve_export(api.opengl32_base, HASH_GLVIEWPORT));
        api.gl_matrix_mode         = reinterpret_cast<fn_glMatrixMode>(resolve_export(api.opengl32_base, HASH_GLMATRIXMODE));
        api.gl_load_identity       = reinterpret_cast<fn_glLoadIdentity>(resolve_export(api.opengl32_base, HASH_GLLOADIDENTITY));
        api.gl_ortho               = reinterpret_cast<fn_glOrtho>(resolve_export(api.opengl32_base, HASH_GLORTHO));
        api.gl_depth_func          = reinterpret_cast<fn_glDepthFunc>(resolve_export(api.opengl32_base, HASH_GLDEPTHFUNC));
        api.gl_blend_func          = reinterpret_cast<fn_glBlendFunc>(resolve_export(api.opengl32_base, HASH_GLBLENDFUNC));
        api.gl_translatef          = reinterpret_cast<fn_glTranslatef>(resolve_export(api.opengl32_base, HASH_GLTRANSLATEF));
        api.gl_scalef              = reinterpret_cast<fn_glScalef>(resolve_export(api.opengl32_base, HASH_GLSCALEF));

        resolve_gl_extensions();
    }

    // GDI32 — SwapBuffers (what LWJGL3/GLFW actually calls, not wglSwapBuffers)
    // MUST use GetProcAddress here because GDI32!SwapBuffers is a forwarded
    // export (→ gdi32full.dll on Win10/11). Our PEB-walk resolve_export returns
    // a pointer to the forwarding string, not the actual function code.
    api.gdi32_base = resolve_module(HASH_GDI32_DLL);
    if (!api.gdi32_base) {
        api.gdi32_base = api.load_library_a("gdi32.dll");
    }
    if (api.gdi32_base && api.get_proc_address) {
        api.gdi_swap_buffers = reinterpret_cast<fn_wglSwapBuffers>(
            api.get_proc_address(static_cast<HMODULE>(api.gdi32_base), "SwapBuffers")
        );
    }

    api.jvm_base = resolve_module(HASH_JVM_DLL);
    if (api.jvm_base) {
        api.jni_get_created_java_vms = reinterpret_cast<fn_JNI_GetCreatedJavaVMs>(resolve_export(api.jvm_base, HASH_JNI_GETCREATEDJAVAVMS));
    }

    // Need at least one swap function (prefer GDI32, fallback to WGL) + JNI
    bool has_swap = api.gdi_swap_buffers || api.wgl_swap_buffers;
    return has_swap && api.jni_get_created_java_vms;
}
