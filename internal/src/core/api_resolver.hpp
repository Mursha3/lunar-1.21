#pragma once
#include "../../include/pic_runtime.hpp"
#include "../../include/api_hash.hpp"

typedef void* HANDLE;
typedef void* HMODULE;
typedef int BOOL;
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef void* LPVOID;
typedef const void* LPCVOID;
typedef unsigned long long SIZE_T;
typedef long LONG;
typedef unsigned long ULONG;
typedef void* HDC;
typedef void* HGLRC;

#define PAGE_READWRITE          0x04
#define PAGE_EXECUTE_READ       0x20
#define PAGE_EXECUTE_READWRITE  0x40
#define MEM_COMMIT              0x1000
#define MEM_RESERVE             0x2000
#define MEM_RELEASE             0x8000
#define FILE_MAP_ALL_ACCESS     0xF001F
#define INVALID_HANDLE_VALUE    ((HANDLE)(intptr_t)-1)
#define PROCESS_QUERY_LIMITED_INFORMATION 0x1000
#define MOUSEEVENTF_LEFTDOWN    0x0002
#define MOUSEEVENTF_LEFTUP      0x0004
#define INPUT_MOUSE             0
#define GL_MODELVIEW_MATRIX     0x0BA6
#define GL_PROJECTION_MATRIX    0x0BA7
#define GL_VIEWPORT             0x0BA2
#define GL_DEPTH_TEST           0x0B71
#define GL_TEXTURE_2D           0x0DE1
#define GL_BLEND                0x0BE2
#define GL_SRC_ALPHA            0x0302
#define GL_ONE_MINUS_SRC_ALPHA  0x0303
#define GL_LINE_LOOP            0x0002
#define GL_LINES                0x0001
#define GL_TRIANGLES            0x0004
#define GL_QUADS                0x0007
#define GL_ALL_ATTRIB_BITS      0x000FFFFF
#define GL_MODELVIEW            0x1700
#define GL_PROJECTION           0x1701
#define GL_NO_ERROR             0
#define GL_LEQUAL               0x0203
#define GL_VERTEX_SHADER        0x8B31
#define GL_FRAGMENT_SHADER      0x8B30
#define GL_COMPILE_STATUS       0x8B81
#define GL_LINK_STATUS          0x8B82
#define GL_ARRAY_BUFFER         0x8892
#define GL_DYNAMIC_DRAW         0x88E8
#define GL_FLOAT                0x1406
#define GL_FALSE                0
#define GL_TRUE                 1
#define GL_COLOR_BUFFER_BIT     0x00004000
#define GL_DEPTH_BUFFER_BIT     0x00000100
#define VK_END                  0x23
#define VK_XBUTTON1             0x05

typedef void (__stdcall* fn_mouse_event)(DWORD, DWORD, DWORD, DWORD, uintptr_t);
typedef DWORD (__stdcall* fn_SendInput)(DWORD, LPVOID, int);
typedef short (__stdcall* fn_GetAsyncKeyState)(int);
typedef HANDLE (__stdcall* fn_FindWindowA)(const char*, const char*);
typedef BOOL (__stdcall* fn_EnumWindows)(void*, intptr_t);
typedef int (__stdcall* fn_GetWindowTextA)(HANDLE, char*, int);
typedef int (__stdcall* fn_GetClassNameA)(HANDLE, char*, int);
typedef HANDLE (__stdcall* fn_GetForegroundWindow)();

typedef LPVOID (__stdcall* fn_VirtualAlloc)(LPVOID, SIZE_T, DWORD, DWORD);
typedef BOOL (__stdcall* fn_VirtualFree)(LPVOID, SIZE_T, DWORD);
typedef BOOL (__stdcall* fn_VirtualProtect)(LPVOID, SIZE_T, DWORD, DWORD*);
typedef void* (__stdcall* fn_GetProcAddress)(HMODULE, const char*);
typedef HMODULE (__stdcall* fn_LoadLibraryA)(const char*);
typedef HMODULE (__stdcall* fn_GetModuleHandleA)(const char*);
typedef DWORD (__stdcall* fn_GetTickCount)();
typedef void (__stdcall* fn_Sleep)(DWORD);
typedef DWORD (__stdcall* fn_GetCurrentProcessId)();
typedef HANDLE (__stdcall* fn_GetCurrentProcess)();
typedef HANDLE (__stdcall* fn_OpenFileMappingA)(DWORD, BOOL, const char*);
typedef LPVOID (__stdcall* fn_MapViewOfFile)(HANDLE, DWORD, DWORD, DWORD, SIZE_T);
typedef BOOL (__stdcall* fn_UnmapViewOfFile)(LPCVOID);
typedef BOOL (__stdcall* fn_CloseHandle)(HANDLE);
typedef DWORD (__stdcall* fn_GetLastError)();
typedef HANDLE (__stdcall* fn_OpenProcess)(DWORD, BOOL, DWORD);
typedef BOOL (__stdcall* fn_FlushInstructionCache)(HANDLE, LPCVOID, SIZE_T);

typedef BOOL (__stdcall* fn_wglSwapBuffers)(HDC);
typedef HGLRC (__stdcall* fn_wglGetCurrentContext)();
typedef void* (__stdcall* fn_wglGetProcAddress)(const char*);
typedef void (__stdcall* fn_glGetFloatv)(unsigned int, float*);
typedef void (__stdcall* fn_glGetIntegerv)(unsigned int, int*);
typedef unsigned int (__stdcall* fn_glGetError)();
typedef void (__stdcall* fn_glDisable)(unsigned int);
typedef void (__stdcall* fn_glEnable)(unsigned int);
typedef void (__stdcall* fn_glBegin)(unsigned int);
typedef void (__stdcall* fn_glEnd)();
typedef void (__stdcall* fn_glVertex2f)(float, float);
typedef void (__stdcall* fn_glVertex3f)(float, float, float);
typedef void (__stdcall* fn_glColor4f)(float, float, float, float);
typedef void (__stdcall* fn_glPushMatrix)();
typedef void (__stdcall* fn_glPopMatrix)();
typedef void (__stdcall* fn_glPushAttrib)(unsigned int);
typedef void (__stdcall* fn_glPopAttrib)();
typedef void (__stdcall* fn_glLineWidth)(float);
typedef void (__stdcall* fn_glViewport)(int, int, int, int);
typedef void (__stdcall* fn_glMatrixMode)(unsigned int);
typedef void (__stdcall* fn_glLoadIdentity)();
typedef void (__stdcall* fn_glOrtho)(double, double, double, double, double, double);
typedef void (__stdcall* fn_glDepthFunc)(unsigned int);
typedef void (__stdcall* fn_glBlendFunc)(unsigned int, unsigned int);
typedef void (__stdcall* fn_glTranslatef)(float, float, float);
typedef void (__stdcall* fn_glScalef)(float, float, float);

typedef unsigned int (__stdcall* fn_glCreateShader)(unsigned int);
typedef void (__stdcall* fn_glShaderSource)(unsigned int, int, const char**, const int*);
typedef void (__stdcall* fn_glCompileShader)(unsigned int);
typedef unsigned int (__stdcall* fn_glCreateProgram)();
typedef void (__stdcall* fn_glAttachShader)(unsigned int, unsigned int);
typedef void (__stdcall* fn_glLinkProgram)(unsigned int);
typedef void (__stdcall* fn_glUseProgram)(unsigned int);
typedef int (__stdcall* fn_glGetUniformLocation)(unsigned int, const char*);
typedef void (__stdcall* fn_glUniformMatrix4fv)(int, int, unsigned char, const float*);
typedef void (__stdcall* fn_glUniform4f)(int, float, float, float, float);
typedef void (__stdcall* fn_glDeleteShader)(unsigned int);
typedef void (__stdcall* fn_glDeleteProgram)(unsigned int);
typedef void (__stdcall* fn_glGetShaderiv)(unsigned int, unsigned int, int*);
typedef void (__stdcall* fn_glGenBuffers)(int, unsigned int*);
typedef void (__stdcall* fn_glBindBuffer)(unsigned int, unsigned int);
typedef void (__stdcall* fn_glBufferData)(unsigned int, intptr_t, const void*, unsigned int);
typedef void (__stdcall* fn_glGenVertexArrays)(int, unsigned int*);
typedef void (__stdcall* fn_glBindVertexArray)(unsigned int);
typedef void (__stdcall* fn_glVertexAttribPointer)(unsigned int, int, unsigned int, unsigned char, int, const void*);
typedef void (__stdcall* fn_glEnableVertexAttribArray)(unsigned int);
typedef void (__stdcall* fn_glDeleteBuffers)(int, const unsigned int*);
typedef void (__stdcall* fn_glDeleteVertexArrays)(int, const unsigned int*);
typedef void (__stdcall* fn_glDrawArrays)(unsigned int, int, int);

typedef int (__stdcall* fn_JNI_GetCreatedJavaVMs)(void**, int, int*);

struct ResolvedAPI {
    fn_VirtualAlloc             virtual_alloc;
    fn_VirtualFree              virtual_free;
    fn_VirtualProtect           virtual_protect;
    fn_GetProcAddress           get_proc_address;
    fn_LoadLibraryA             load_library_a;
    fn_GetModuleHandleA         get_module_handle_a;
    fn_GetTickCount             get_tick_count;
    fn_Sleep                    sleep;
    fn_GetCurrentProcessId      get_current_process_id;
    fn_GetCurrentProcess        get_current_process;
    fn_OpenFileMappingA         open_file_mapping_a;
    fn_MapViewOfFile            map_view_of_file;
    fn_UnmapViewOfFile          unmap_view_of_file;
    fn_CloseHandle              close_handle;
    fn_GetLastError             get_last_error;
    fn_OpenProcess              open_process;
    fn_FlushInstructionCache    flush_instruction_cache;

    fn_mouse_event              mouse_event_fn;
    fn_SendInput                send_input;
    fn_GetAsyncKeyState         get_async_key_state;
    fn_FindWindowA              find_window_a;
    fn_EnumWindows              enum_windows;
    fn_GetWindowTextA           get_window_text_a;
    fn_GetClassNameA            get_class_name_a;
    fn_GetForegroundWindow      get_foreground_window;

    fn_wglSwapBuffers           wgl_swap_buffers;
    fn_wglGetCurrentContext     wgl_get_current_context;
    fn_wglGetProcAddress        wgl_get_proc_address;
    fn_glGetFloatv              gl_get_floatv;
    fn_glGetIntegerv            gl_get_integerv;
    fn_glGetError               gl_get_error;
    fn_glDisable                gl_disable;
    fn_glEnable                 gl_enable;
    fn_glBegin                  gl_begin;
    fn_glEnd                    gl_end;
    fn_glVertex2f               gl_vertex2f;
    fn_glVertex3f               gl_vertex3f;
    fn_glColor4f                gl_color4f;
    fn_glPushMatrix             gl_push_matrix;
    fn_glPopMatrix              gl_pop_matrix;
    fn_glPushAttrib             gl_push_attrib;
    fn_glPopAttrib              gl_pop_attrib;
    fn_glLineWidth              gl_line_width;
    fn_glViewport               gl_viewport;
    fn_glMatrixMode             gl_matrix_mode;
    fn_glLoadIdentity           gl_load_identity;
    fn_glOrtho                  gl_ortho;
    fn_glDepthFunc              gl_depth_func;
    fn_glBlendFunc              gl_blend_func;
    fn_glTranslatef             gl_translatef;
    fn_glScalef                 gl_scalef;

    fn_glCreateShader           gl_create_shader;
    fn_glShaderSource           gl_shader_source;
    fn_glCompileShader          gl_compile_shader;
    fn_glCreateProgram          gl_create_program;
    fn_glAttachShader           gl_attach_shader;
    fn_glLinkProgram            gl_link_program;
    fn_glUseProgram             gl_use_program;
    fn_glGetUniformLocation     gl_get_uniform_location;
    fn_glUniformMatrix4fv       gl_uniform_matrix4fv;
    fn_glUniform4f              gl_uniform4f;
    fn_glDeleteShader           gl_delete_shader;
    fn_glDeleteProgram          gl_delete_program;
    fn_glGetShaderiv            gl_get_shaderiv;
    fn_glGenBuffers             gl_gen_buffers;
    fn_glBindBuffer             gl_bind_buffer;
    fn_glBufferData             gl_buffer_data;
    fn_glGenVertexArrays        gl_gen_vertex_arrays;
    fn_glBindVertexArray        gl_bind_vertex_array;
    fn_glVertexAttribPointer    gl_vertex_attrib_pointer;
    fn_glEnableVertexAttribArray gl_enable_vertex_attrib_array;
    fn_glDeleteBuffers          gl_delete_buffers;
    fn_glDeleteVertexArrays     gl_delete_vertex_arrays;
    fn_glDrawArrays             gl_draw_arrays;

    fn_JNI_GetCreatedJavaVMs    jni_get_created_java_vms;

    fn_wglSwapBuffers           gdi_swap_buffers;

    void* kernel32_base;
    void* user32_base;
    void* opengl32_base;
    void* gdi32_base;
    void* jvm_base;
};

class ApiResolver {
public:
    static bool initialize();
    static void* resolve_module(uint32_t name_hash);
    static void* resolve_export(void* module_base, uint32_t func_hash);
    static ResolvedAPI api;

private:
    static void* get_peb();
    static void resolve_gl_extensions();
};
