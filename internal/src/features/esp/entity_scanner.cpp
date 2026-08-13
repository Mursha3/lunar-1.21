#include "entity_scanner.hpp"
#include "../../core/config.hpp"

EntityData EntityScanner::entities[CHRONOS_MAX_ENTITIES] = {};
int        EntityScanner::entity_count = 0;
Vec3       EntityScanner::local_player_pos = {};
bool       EntityScanner::has_local_player = false;

void EntityScanner::update() {
    if (!ClassResolver::ready) return;

    auto jni = jni_env(JNIBridge::get_env());
    auto e = JNIBridge::get_env();
    if (!e) return;

    jobject mc = FieldAccessor::get_minecraft_instance();
    if (!mc) return;

    jobject player = FieldAccessor::get_player(mc);
    if (!player) {
        jni->DeleteLocalRef(e, mc);
        has_local_player = false;
        entity_count = 0;
        return;
    }

    double px = FieldAccessor::get_entity_x(player);
    double py = FieldAccessor::get_entity_y(player);
    double pz = FieldAccessor::get_entity_z(player);
    local_player_pos = { static_cast<float>(px), static_cast<float>(py), static_cast<float>(pz) };
    has_local_player = true;

    jobject level = FieldAccessor::get_level(mc);
    if (!level) {
        jni->DeleteLocalRef(e, player);
        jni->DeleteLocalRef(e, mc);
        entity_count = 0;
        return;
    }

    int count = 0;
    FieldAccessor::get_all_entities(level, entities, CHRONOS_MAX_ENTITIES, &count, local_player_pos);
    entity_count = count;

    jni->DeleteLocalRef(e, level);
    jni->DeleteLocalRef(e, player);
    jni->DeleteLocalRef(e, mc);
}
