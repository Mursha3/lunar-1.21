#pragma once
#include "../../../include/math_types.hpp"

class WorldToScreen {
public:
    static bool project(const Vec3& world_pos, const float view[16], const float proj[16],
                        const int viewport[4], Vec2* out_screen);
    static bool project_bb(const BoundingBox& bb, const float view[16], const float proj[16],
                           const int viewport[4], Vec2* out_min, Vec2* out_max);
};
