// ============================================================
// esp_hook.cpp — MinHook on glfwSwapBuffers + matrix math + 2D draw
// ============================================================
#include "esp_hook.h"
#include "jni_cache.h"
#include <windows.h>
#include <GL/gl.h>
#include <MinHook.h>
#include <atomic>
#include <algorithm>
#include <cmath>

namespace esp {

#ifndef GL_MODELVIEW_MATRIX
#define GL_MODELVIEW_MATRIX  0x0BA6
#endif
#ifndef GL_PROJECTION_MATRIX
#define GL_PROJECTION_MATRIX 0x0BA7
#endif

using glfwSwapBuffers_t = void(__cdecl*)(void*);
static glfwSwapBuffers_t oSwap = nullptr;
static void*             pSwap = nullptr;
static std::atomic<int>  in_frame { 0 };
static std::atomic<bool> alive    { false };

static Viewport g_vp {};
static Mat4     g_view {};
static Mat4     g_proj {};

const Viewport& current_viewport() { return g_vp;   }
const Mat4&     current_view()     { return g_view; }
const Mat4&     current_proj()     { return g_proj; }

static inline void mat_mul_vec4(const Mat4& M, const float v[4], float o[4]) {
    for (int r = 0; r < 4; ++r) {
        o[r] = M.m[0*4+r]*v[0] + M.m[1*4+r]*v[1]
             + M.m[2*4+r]*v[2] + M.m[3*4+r]*v[3];
    }
}

bool world_to_screen(double wx, double wy, double wz,
                     float& sx, float& sy) {
    float in [4] = { (float)wx, (float)wy, (float)wz, 1.0f };
    float eye[4], clip[4];
    mat_mul_vec4(g_view, in,  eye);
    mat_mul_vec4(g_proj, eye, clip);
    if (clip[3] <= 0.001f) return false;
    float ndc_x = clip[0] / clip[3];
    float ndc_y = clip[1] / clip[3];
    float ndc_z = clip[2] / clip[3];
    if (ndc_z <= -1.0f || ndc_z >= 1.0f) return false;
    sx = g_vp.x + (ndc_x * 0.5f + 0.5f) * (float)g_vp.w;
    float gl_y = g_vp.y + (ndc_y * 0.5f + 0.5f) * (float)g_vp.h;
    sy = (float)g_vp.h - gl_y;
    return true;
}

void draw_box_2d(float x0, float y0, float x1, float y1) {
    if (x1 < x0) std::swap(x0, x1);
    if (y1 < y0) std::swap(y0, y1);
    glLineWidth(1.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x0, y0);
        glVertex2f(x1, y0);
        glVertex2f(x1, y1);
        glVertex2f(x0, y1);
    glEnd();
}

static void render_prologue() {
    GLint vp[4] = {};
    glGetIntegerv(GL_VIEWPORT, vp);
    g_vp = { vp[0], vp[1], vp[2], vp[3] };
    glGetFloatv(GL_MODELVIEW_MATRIX,  g_view.m);
    glGetFloatv(GL_PROJECTION_MATRIX, g_proj.m);

    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushClientAttrib(GL_CLIENT_ALL_ATTRIB_BITS);
    glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity();
    glOrtho(0.0, (double)g_vp.w, (double)g_vp.h, 0.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);  glPushMatrix(); glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glEnable (GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_LINE_SMOOTH);
}

static void render_epilogue() {
    glMatrixMode(GL_MODELVIEW);  glPopMatrix();
    glMatrixMode(GL_PROJECTION); glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopClientAttrib();
    glPopAttrib();
}

static void __cdecl hkSwapBuffers(void* window) {
    if (alive.load(std::memory_order_acquire) &&
        jni_cache().ready.load(std::memory_order_acquire))
    {
        in_frame.fetch_add(1, std::memory_order_acq_rel);
        JavaVM* vm = jni_cache().vm;
        JNIEnv* env = nullptr;
        bool need_detach = false;
        jint st = vm->GetEnv((void**)&env, JNI_VERSION_10);
        if (st == JNI_EDETACHED) {
            if (vm->AttachCurrentThread((void**)&env, nullptr) == JNI_OK)
                need_detach = true;
        }
        if (env) {
            render_prologue();
            run_entity_loop(env);
            render_epilogue();
            if (env->ExceptionCheck()) env->ExceptionClear();
            if (need_detach) vm->DetachCurrentThread();
        }
        in_frame.fetch_sub(1, std::memory_order_acq_rel);
    }
    oSwap(window);
}

bool init(JavaVM* vm) {
    if (!jni_cache().ready.load(std::memory_order_acquire)) return false;

    HMODULE glfw = GetModuleHandleW(L"glfw.dll");
    if (!glfw) glfw = LoadLibraryW(L"glfw.dll");
    if (!glfw) return false;
    pSwap = (void*)GetProcAddress(glfw, "glfwSwapBuffers");
    if (!pSwap) return false;

    MH_STATUS mi = MH_Initialize();
    if (mi != MH_OK && mi != MH_ERROR_ALREADY_INITIALIZED) return false;

    if (MH_CreateHook(pSwap, (void*)&hkSwapBuffers,
                      reinterpret_cast<LPVOID*>(&oSwap)) != MH_OK)
        return false;
    if (MH_EnableHook(pSwap) != MH_OK) return false;

    alive.store(true, std::memory_order_release);
    (void)vm;
    return true;
}

void shutdown() {
    alive.store(false, std::memory_order_release);
    if (pSwap) {
        MH_DisableHook(pSwap);
        MH_RemoveHook (pSwap);
    }
    for (int spin = 0; in_frame.load(std::memory_order_acquire) && spin < 500; ++spin)
        Sleep(2);
    jni_cache_shutdown();
    MH_Uninitialize();
    pSwap = nullptr;
    oSwap = nullptr;
}

} // namespace esp
