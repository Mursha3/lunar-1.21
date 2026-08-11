// ============================================================
// jni_cache.h — Minecraft 1.21 class/method/field ID cache
// ============================================================
#pragma once
#include <jni.h>
#include <atomic>

namespace esp {

struct JniCache {
    JavaVM* vm = nullptr;

    // net/minecraft/client/Minecraft
    jclass    cls_Minecraft         = nullptr;
    jmethodID mid_getInstance       = nullptr;
    jfieldID  fid_level             = nullptr;
    jfieldID  fid_player            = nullptr;

    // net/minecraft/client/multiplayer/ClientLevel
    jclass    cls_ClientLevel       = nullptr;
    jmethodID mid_players           = nullptr;

    // java/util/List
    jclass    cls_List              = nullptr;
    jmethodID mid_toArray           = nullptr;

    // net/minecraft/world/entity/Entity
    jclass    cls_Entity            = nullptr;
    jmethodID mid_getX              = nullptr;
    jmethodID mid_getY              = nullptr;
    jmethodID mid_getZ              = nullptr;
    jmethodID mid_getBoundingBox    = nullptr;

    // net/minecraft/world/phys/AABB
    jclass    cls_AABB              = nullptr;
    jfieldID  fid_minX = nullptr, fid_minY = nullptr, fid_minZ = nullptr;
    jfieldID  fid_maxX = nullptr, fid_maxY = nullptr, fid_maxZ = nullptr;

    std::atomic<bool> ready { false };
};

bool     jni_cache_init(JavaVM* vm);
void     jni_cache_shutdown();
JniCache& jni_cache();

} // namespace esp
