// ============================================================
// entity_loop.cpp — per-frame Minecraft entity walk + ESP draw
// ============================================================
#include "esp_hook.h"
#include "jni_cache.h"
#include <jni.h>
#include <algorithm>
#include <limits>

namespace esp {

struct ScreenBox { float x0, y0, x1, y1; bool any_visible; };

static ScreenBox project_aabb(double minX, double minY, double minZ,
                              double maxX, double maxY, double maxZ) {
    ScreenBox b{};
    b.x0 = b.y0 =  std::numeric_limits<float>::infinity();
    b.x1 = b.y1 = -std::numeric_limits<float>::infinity();
    b.any_visible = false;

    const double xs[2] = { minX, maxX };
    const double ys[2] = { minY, maxY };
    const double zs[2] = { minZ, maxZ };
    for (int i = 0; i < 8; ++i) {
        double x = xs[(i     ) & 1];
        double y = ys[(i >> 1) & 1];
        double z = zs[(i >> 2) & 1];
        float  sx = 0.f, sy = 0.f;
        if (!world_to_screen(x, y, z, sx, sy)) continue;
        b.any_visible = true;
        if (sx < b.x0) b.x0 = sx;
        if (sy < b.y0) b.y0 = sy;
        if (sx > b.x1) b.x1 = sx;
        if (sy > b.y1) b.y1 = sy;
    }
    return b;
}

struct LocalRef {
    JNIEnv*  env;
    jobject  ref;
    LocalRef(JNIEnv* e, jobject r) : env(e), ref(r) {}
    ~LocalRef() { if (ref) env->DeleteLocalRef(ref); }
    operator jobject()   const { return ref; }
    explicit operator bool() const { return ref != nullptr; }
};

void run_entity_loop(JNIEnv* env) {
    auto& c = jni_cache();

    LocalRef mc(env, env->CallStaticObjectMethod(
        c.cls_Minecraft, c.mid_getInstance));
    if (env->ExceptionCheck()) { env->ExceptionClear(); return; }
    if (!mc) return;

    LocalRef level(env, env->GetObjectField(mc, c.fid_level));
    if (!level) return;
    LocalRef local_player(env, env->GetObjectField(mc, c.fid_player));

    LocalRef list(env, env->CallObjectMethod(level, c.mid_players));
    if (env->ExceptionCheck()) { env->ExceptionClear(); return; }
    if (!list) return;

    LocalRef arr_obj(env, env->CallObjectMethod(list, c.mid_toArray));
    if (env->ExceptionCheck()) { env->ExceptionClear(); return; }
    if (!arr_obj) return;
    auto     arr = (jobjectArray)arr_obj.ref;
    jsize    n   = env->GetArrayLength(arr);

    const auto& vp = current_viewport();

    for (jsize i = 0; i < n; ++i) {
        LocalRef ent(env, env->GetObjectArrayElement(arr, i));
        if (!ent) continue;

        if (local_player &&
            env->IsSameObject(ent, local_player) == JNI_TRUE)
            continue;

        LocalRef aabb(env, env->CallObjectMethod(ent, c.mid_getBoundingBox));
        if (env->ExceptionCheck()) { env->ExceptionClear(); continue; }
        if (!aabb) continue;

        double mnX = env->GetDoubleField(aabb, c.fid_minX);
        double mnY = env->GetDoubleField(aabb, c.fid_minY);
        double mnZ = env->GetDoubleField(aabb, c.fid_minZ);
        double mxX = env->GetDoubleField(aabb, c.fid_maxX);
        double mxY = env->GetDoubleField(aabb, c.fid_maxY);
        double mxZ = env->GetDoubleField(aabb, c.fid_maxZ);

        ScreenBox b = project_aabb(mnX, mnY, mnZ, mxX, mxY, mxZ);
        if (!b.any_visible) continue;

        b.x0 = std::clamp(b.x0, 0.0f, (float)vp.w);
        b.x1 = std::clamp(b.x1, 0.0f, (float)vp.w);
        b.y0 = std::clamp(b.y0, 0.0f, (float)vp.h);
        b.y1 = std::clamp(b.y1, 0.0f, (float)vp.h);

        if (b.x1 - b.x0 < 1.0f || b.y1 - b.y0 < 1.0f) continue;

        draw_box_2d(b.x0, b.y0, b.x1, b.y1);
    }
}

} // namespace esp
