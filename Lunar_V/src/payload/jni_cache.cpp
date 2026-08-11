// ============================================================
// jni_cache.cpp — resolves 1.21 IDs, holds classes as global refs
// ============================================================
#include "jni_cache.h"

namespace esp {

static JniCache g_cache;

JniCache& jni_cache() { return g_cache; }

#define REQ(x) do { if (!(x)) return false; } while(0)

bool jni_cache_init(JavaVM* vm) {
    if (!vm) return false;
    g_cache.vm = vm;

    JNIEnv* env = nullptr;
    if (vm->GetEnv((void**)&env, JNI_VERSION_10) != JNI_OK || !env)
        return false;

    jclass local = env->FindClass("net/minecraft/client/Minecraft");
    if (env->ExceptionCheck()) { env->ExceptionClear(); return false; }
    REQ(local);
    g_cache.cls_Minecraft = (jclass)env->NewGlobalRef(local);
    env->DeleteLocalRef(local);

    g_cache.mid_getInstance = env->GetStaticMethodID(
        g_cache.cls_Minecraft, "getInstance",
        "()Lnet/minecraft/client/Minecraft;");
    REQ(g_cache.mid_getInstance);

    g_cache.fid_level = env->GetFieldID(
        g_cache.cls_Minecraft, "level",
        "Lnet/minecraft/client/multiplayer/ClientLevel;");
    REQ(g_cache.fid_level);

    g_cache.fid_player = env->GetFieldID(
        g_cache.cls_Minecraft, "player",
        "Lnet/minecraft/client/player/LocalPlayer;");
    REQ(g_cache.fid_player);

    local = env->FindClass("net/minecraft/client/multiplayer/ClientLevel");
    if (env->ExceptionCheck()) { env->ExceptionClear(); return false; }
    REQ(local);
    g_cache.cls_ClientLevel = (jclass)env->NewGlobalRef(local);
    env->DeleteLocalRef(local);

    g_cache.mid_players = env->GetMethodID(
        g_cache.cls_ClientLevel, "players", "()Ljava/util/List;");
    REQ(g_cache.mid_players);

    local = env->FindClass("java/util/List");
    REQ(local);
    g_cache.cls_List = (jclass)env->NewGlobalRef(local);
    env->DeleteLocalRef(local);

    g_cache.mid_toArray = env->GetMethodID(
        g_cache.cls_List, "toArray", "()[Ljava/lang/Object;");
    REQ(g_cache.mid_toArray);

    local = env->FindClass("net/minecraft/world/entity/Entity");
    if (env->ExceptionCheck()) { env->ExceptionClear(); return false; }
    REQ(local);
    g_cache.cls_Entity = (jclass)env->NewGlobalRef(local);
    env->DeleteLocalRef(local);

    g_cache.mid_getX = env->GetMethodID(g_cache.cls_Entity, "getX", "()D");
    g_cache.mid_getY = env->GetMethodID(g_cache.cls_Entity, "getY", "()D");
    g_cache.mid_getZ = env->GetMethodID(g_cache.cls_Entity, "getZ", "()D");
    REQ(g_cache.mid_getX); REQ(g_cache.mid_getY); REQ(g_cache.mid_getZ);

    g_cache.mid_getBoundingBox = env->GetMethodID(
        g_cache.cls_Entity, "getBoundingBox",
        "()Lnet/minecraft/world/phys/AABB;");
    REQ(g_cache.mid_getBoundingBox);

    local = env->FindClass("net/minecraft/world/phys/AABB");
    if (env->ExceptionCheck()) { env->ExceptionClear(); return false; }
    REQ(local);
    g_cache.cls_AABB = (jclass)env->NewGlobalRef(local);
    env->DeleteLocalRef(local);

    g_cache.fid_minX = env->GetFieldID(g_cache.cls_AABB, "minX", "D");
    g_cache.fid_minY = env->GetFieldID(g_cache.cls_AABB, "minY", "D");
    g_cache.fid_minZ = env->GetFieldID(g_cache.cls_AABB, "minZ", "D");
    g_cache.fid_maxX = env->GetFieldID(g_cache.cls_AABB, "maxX", "D");
    g_cache.fid_maxY = env->GetFieldID(g_cache.cls_AABB, "maxY", "D");
    g_cache.fid_maxZ = env->GetFieldID(g_cache.cls_AABB, "maxZ", "D");
    REQ(g_cache.fid_minX); REQ(g_cache.fid_minY); REQ(g_cache.fid_minZ);
    REQ(g_cache.fid_maxX); REQ(g_cache.fid_maxY); REQ(g_cache.fid_maxZ);

    if (env->ExceptionCheck()) { env->ExceptionClear(); return false; }
    g_cache.ready.store(true, std::memory_order_release);
    return true;
}
#undef REQ

void jni_cache_shutdown() {
    g_cache.ready.store(false, std::memory_order_release);
    JNIEnv* env = nullptr;
    if (!g_cache.vm) return;
    if (g_cache.vm->GetEnv((void**)&env, JNI_VERSION_10) != JNI_OK || !env)
        return;

    auto drop = [&](jclass& c){ if (c) { env->DeleteGlobalRef(c); c=nullptr; } };
    drop(g_cache.cls_Minecraft);
    drop(g_cache.cls_ClientLevel);
    drop(g_cache.cls_List);
    drop(g_cache.cls_Entity);
    drop(g_cache.cls_AABB);

    g_cache.mid_getInstance = g_cache.mid_players = g_cache.mid_toArray =
    g_cache.mid_getX = g_cache.mid_getY = g_cache.mid_getZ =
    g_cache.mid_getBoundingBox = nullptr;
    g_cache.fid_level = g_cache.fid_player =
    g_cache.fid_minX = g_cache.fid_minY = g_cache.fid_minZ =
    g_cache.fid_maxX = g_cache.fid_maxY = g_cache.fid_maxZ = nullptr;
    g_cache.vm = nullptr;
}

} // namespace esp
