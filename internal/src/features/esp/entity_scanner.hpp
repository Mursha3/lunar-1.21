#pragma once
#include "../../../include/math_types.hpp"
#include "../../jvm/field_accessor.hpp"

class EntityScanner {
public:
    static EntityData entities[CHRONOS_MAX_ENTITIES];
    static int        entity_count;
    static Vec3       local_player_pos;
    static bool       has_local_player;

    static void update();
};
