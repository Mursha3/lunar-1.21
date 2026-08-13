#include "crosshair_check.hpp"
#include "../../core/config.hpp"
#include "../../jvm/class_resolver.hpp"

bool CrosshairCheck::is_targeting_enemy() {
    if (!ClassResolver::ready) return false;
    auto jni = jni_env(JNIBridge::get_env());
    auto e = JNIBridge::get_env();

    jobject mc = FieldAccessor::get_minecraft_instance();
    if (!mc) return false;

    jobject entity = FieldAccessor::get_crosshair_entity(mc);
    if (!entity) {
        jni->DeleteLocalRef(e, mc);
        return false;
    }

    if (!FieldAccessor::is_player(entity)) {
        jni->DeleteLocalRef(e, entity);
        jni->DeleteLocalRef(e, mc);
        return false;
    }

    jobject local_player = FieldAccessor::get_player(mc);
    if (local_player) {
        bool same_team = FieldAccessor::are_same_team(entity, local_player);
        jni->DeleteLocalRef(e, local_player);
        if (same_team) {
            jni->DeleteLocalRef(e, entity);
            jni->DeleteLocalRef(e, mc);
            return false;
        }
    }

    jni->DeleteLocalRef(e, entity);
    jni->DeleteLocalRef(e, mc);
    return true;
}

bool CrosshairCheck::is_targeting_player() {
    if (!ClassResolver::ready) return false;
    auto jni = jni_env(JNIBridge::get_env());
    auto e = JNIBridge::get_env();

    jobject mc = FieldAccessor::get_minecraft_instance();
    if (!mc) return false;

    jobject entity = FieldAccessor::get_crosshair_entity(mc);
    if (!entity) {
        jni->DeleteLocalRef(e, mc);
        return false;
    }

    bool is_player = FieldAccessor::is_player(entity);
    jni->DeleteLocalRef(e, entity);
    jni->DeleteLocalRef(e, mc);
    return is_player;
}

jobject CrosshairCheck::get_crosshair_entity() {
    if (!ClassResolver::ready) return nullptr;
    jobject mc = FieldAccessor::get_minecraft_instance();
    if (!mc) return nullptr;

    jobject entity = FieldAccessor::get_crosshair_entity(mc);
    auto jni = jni_env(JNIBridge::get_env());
    jni->DeleteLocalRef(JNIBridge::get_env(), mc);
    return entity;
}
