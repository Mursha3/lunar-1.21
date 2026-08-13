#pragma once
#include "pic_runtime.hpp"

constexpr uint32_t djb2(const char* str) {
    uint32_t hash = 5381;
    while (*str) {
        hash = ((hash << 5) + hash) + static_cast<uint8_t>(*str);
        ++str;
    }
    return hash;
}

constexpr uint32_t djb2_lower(const char* str) {
    uint32_t hash = 5381;
    while (*str) {
        char c = *str;
        if (c >= 'A' && c <= 'Z') c += 32;
        hash = ((hash << 5) + hash) + static_cast<uint8_t>(c);
        ++str;
    }
    return hash;
}

constexpr uint32_t HASH_KERNEL32_DLL       = djb2_lower("kernel32.dll");
constexpr uint32_t HASH_USER32_DLL         = djb2_lower("user32.dll");
constexpr uint32_t HASH_OPENGL32_DLL       = djb2_lower("opengl32.dll");
constexpr uint32_t HASH_JVM_DLL            = djb2_lower("jvm.dll");

constexpr uint32_t HASH_VIRTUALALLOC       = djb2("VirtualAlloc");
constexpr uint32_t HASH_VIRTUALFREE        = djb2("VirtualFree");
constexpr uint32_t HASH_VIRTUALPROTECT     = djb2("VirtualProtect");
constexpr uint32_t HASH_VIRTUALQUERY       = djb2("VirtualQuery");
constexpr uint32_t HASH_GETPROCADDRESS     = djb2("GetProcAddress");
constexpr uint32_t HASH_LOADLIBRARYA       = djb2("LoadLibraryA");
constexpr uint32_t HASH_GETMODULEHANDLEA   = djb2("GetModuleHandleA");
constexpr uint32_t HASH_GETTICKCOUNT       = djb2("GetTickCount");
constexpr uint32_t HASH_SLEEP              = djb2("Sleep");
constexpr uint32_t HASH_GETCURRENTPROCESSID = djb2("GetCurrentProcessId");
constexpr uint32_t HASH_CREATEFILEMAPPINGA = djb2("CreateFileMappingA");
constexpr uint32_t HASH_OPENFILEMAPPINGA   = djb2("OpenFileMappingA");
constexpr uint32_t HASH_MAPVIEWOFFILE      = djb2("MapViewOfFile");
constexpr uint32_t HASH_UNMAPVIEWOFFILE    = djb2("UnmapViewOfFile");
constexpr uint32_t HASH_CLOSEHANDLE        = djb2("CloseHandle");
constexpr uint32_t HASH_GETLASTERROR       = djb2("GetLastError");
constexpr uint32_t HASH_OPENPROCESS        = djb2("OpenProcess");
constexpr uint32_t HASH_GETCURRENTPROCESS  = djb2("GetCurrentProcess");
constexpr uint32_t HASH_FLUSHINSTRUCTIONCACHE = djb2("FlushInstructionCache");
constexpr uint32_t HASH_INTERLOCKEDCOMPAREEXCHANGE = djb2("InterlockedCompareExchange");

constexpr uint32_t HASH_MOUSE_EVENT        = djb2("mouse_event");
constexpr uint32_t HASH_SENDINPUT          = djb2("SendInput");
constexpr uint32_t HASH_GETASYNCKEYSTATE   = djb2("GetAsyncKeyState");
constexpr uint32_t HASH_FINDWINDOWA        = djb2("FindWindowA");
constexpr uint32_t HASH_ENUMWINDOWS        = djb2("EnumWindows");
constexpr uint32_t HASH_GETWINDOWTEXTA     = djb2("GetWindowTextA");
constexpr uint32_t HASH_GETCLASSNAMEA      = djb2("GetClassNameA");
constexpr uint32_t HASH_GETFOREGROUNDWINDOW = djb2("GetForegroundWindow");

constexpr uint32_t HASH_GDI32_DLL          = djb2_lower("gdi32.dll");
constexpr uint32_t HASH_SWAPBUFFERS        = djb2("SwapBuffers");
constexpr uint32_t HASH_WGLSWAPBUFFERS     = djb2("wglSwapBuffers");
constexpr uint32_t HASH_WGLGETCURRENTCONTEXT = djb2("wglGetCurrentContext");
constexpr uint32_t HASH_GLGETFLOATV        = djb2("glGetFloatv");
constexpr uint32_t HASH_GLGETINTEGERV      = djb2("glGetIntegerv");
constexpr uint32_t HASH_GLGETERROR         = djb2("glGetError");
constexpr uint32_t HASH_GLDISABLE          = djb2("glDisable");
constexpr uint32_t HASH_GLENABLE           = djb2("glEnable");
constexpr uint32_t HASH_GLBEGIN            = djb2("glBegin");
constexpr uint32_t HASH_GLEND              = djb2("glEnd");
constexpr uint32_t HASH_GLVERTEX2F         = djb2("glVertex2f");
constexpr uint32_t HASH_GLVERTEX3F         = djb2("glVertex3f");
constexpr uint32_t HASH_GLCOLOR4F          = djb2("glColor4f");
constexpr uint32_t HASH_GLPUSHMATRIX       = djb2("glPushMatrix");
constexpr uint32_t HASH_GLPOPMATRIX        = djb2("glPopMatrix");
constexpr uint32_t HASH_GLPUSHATTRIB       = djb2("glPushAttrib");
constexpr uint32_t HASH_GLPOPATTRIB        = djb2("glPopAttrib");
constexpr uint32_t HASH_GLLINEWIDTH        = djb2("glLineWidth");
constexpr uint32_t HASH_GLVIEWPORT         = djb2("glViewport");
constexpr uint32_t HASH_GLMATRIXMODE       = djb2("glMatrixMode");
constexpr uint32_t HASH_GLLOADIDENTITY     = djb2("glLoadIdentity");
constexpr uint32_t HASH_GLORTHO            = djb2("glOrtho");
constexpr uint32_t HASH_GLDEPTHFUNC        = djb2("glDepthFunc");
constexpr uint32_t HASH_GLBLENDFUNC        = djb2("glBlendFunc");
constexpr uint32_t HASH_GLTRANSLATEF       = djb2("glTranslatef");
constexpr uint32_t HASH_GLSCALEF           = djb2("glScalef");
constexpr uint32_t HASH_GLROTATEF          = djb2("glRotatef");

constexpr uint32_t HASH_GLGENBUFFERS       = djb2("glGenBuffers");
constexpr uint32_t HASH_GLBINDBUFFER       = djb2("glBindBuffer");
constexpr uint32_t HASH_GLBUFFERDATA       = djb2("glBufferData");
constexpr uint32_t HASH_GLGENVERTEXARRAYS  = djb2("glGenVertexArrays");
constexpr uint32_t HASH_GLBINDVERTEXARRAY  = djb2("glBindVertexArray");
constexpr uint32_t HASH_GLVERTEXATTRIBPOINTER = djb2("glVertexAttribPointer");
constexpr uint32_t HASH_GLENABLEVERTEXATTRIBARRAY = djb2("glEnableVertexAttribArray");
constexpr uint32_t HASH_GLUSEPROGRAM       = djb2("glUseProgram");
constexpr uint32_t HASH_GLCREATESHADER      = djb2("glCreateShader");
constexpr uint32_t HASH_GLSHADERSOURCE     = djb2("glShaderSource");
constexpr uint32_t HASH_GLCOMPILESHADER    = djb2("glCompileShader");
constexpr uint32_t HASH_GLCREATEPROGRAM    = djb2("glCreateProgram");
constexpr uint32_t HASH_GLATTACHSHADER     = djb2("glAttachShader");
constexpr uint32_t HASH_GLLINKPROGRAM      = djb2("glLinkProgram");
constexpr uint32_t HASH_GLGETUNIFORMLOCATION = djb2("glGetUniformLocation");
constexpr uint32_t HASH_GLUNIFORMMATRIX4FV = djb2("glUniformMatrix4fv");
constexpr uint32_t HASH_GLUNIFORM4F        = djb2("glUniform4f");
constexpr uint32_t HASH_GLDELETESHADER     = djb2("glDeleteShader");
constexpr uint32_t HASH_GLDELETEPROGRAM    = djb2("glDeleteProgram");
constexpr uint32_t HASH_GLDELETEBUFFERS    = djb2("glDeleteBuffers");
constexpr uint32_t HASH_GLDELETEVERTEXARRAYS = djb2("glDeleteVertexArrays");
constexpr uint32_t HASH_GLGETSHADERIV      = djb2("glGetShaderiv");
constexpr uint32_t HASH_GLDRAWARRAYS       = djb2("glDrawArrays");

constexpr uint32_t HASH_WGLGETPROCADDRESS  = djb2("wglGetProcAddress");

constexpr uint32_t HASH_JNI_GETCREATEDJAVAVMS = djb2("JNI_GetCreatedJavaVMs");
