#include "world_to_screen.hpp"

static bool project_point(const float* mvp, const int viewport[4], float wx, float wy, float wz, Vec2* out) {
    float clip[4];
    float in[4] = { wx, wy, wz, 1.0f };
    matrix_vec4_multiply(mvp, in, clip);

    if (clip[3] <= 0.001f) return false;

    float ndc_x = clip[0] / clip[3];
    float ndc_y = clip[1] / clip[3];

    out->x = (ndc_x * 0.5f + 0.5f) * static_cast<float>(viewport[2]) + static_cast<float>(viewport[0]);
    out->y = (1.0f - (ndc_y * 0.5f + 0.5f)) * static_cast<float>(viewport[3]) + static_cast<float>(viewport[1]);
    return true;
}

bool WorldToScreen::project(const Vec3& world_pos, const float view[16], const float proj[16],
                             const int viewport[4], Vec2* out_screen) {
    float mvp[16];
    matrix_multiply(proj, view, mvp);
    return project_point(mvp, viewport, world_pos.x, world_pos.y, world_pos.z, out_screen);
}

bool WorldToScreen::project_bb(const BoundingBox& bb, const float view[16], const float proj[16],
                                const int viewport[4], Vec2* out_min, Vec2* out_max) {
    float mvp[16];
    matrix_multiply(proj, view, mvp);

    float corners[8][3] = {
        { static_cast<float>(bb.min_x), static_cast<float>(bb.min_y), static_cast<float>(bb.min_z) },
        { static_cast<float>(bb.max_x), static_cast<float>(bb.min_y), static_cast<float>(bb.min_z) },
        { static_cast<float>(bb.min_x), static_cast<float>(bb.max_y), static_cast<float>(bb.min_z) },
        { static_cast<float>(bb.max_x), static_cast<float>(bb.max_y), static_cast<float>(bb.min_z) },
        { static_cast<float>(bb.min_x), static_cast<float>(bb.min_y), static_cast<float>(bb.max_z) },
        { static_cast<float>(bb.max_x), static_cast<float>(bb.min_y), static_cast<float>(bb.max_z) },
        { static_cast<float>(bb.min_x), static_cast<float>(bb.max_y), static_cast<float>(bb.max_z) },
        { static_cast<float>(bb.max_x), static_cast<float>(bb.max_y), static_cast<float>(bb.max_z) }
    };

    float screen_min_x =  1e9f;
    float screen_min_y =  1e9f;
    float screen_max_x = -1e9f;
    float screen_max_y = -1e9f;
    int   visible = 0;

    for (int i = 0; i < 8; ++i) {
        Vec2 screen;
        if (project_point(mvp, viewport, corners[i][0], corners[i][1], corners[i][2], &screen)) {
            if (screen.x < screen_min_x) screen_min_x = screen.x;
            if (screen.y < screen_min_y) screen_min_y = screen.y;
            if (screen.x > screen_max_x) screen_max_x = screen.x;
            if (screen.y > screen_max_y) screen_max_y = screen.y;
            ++visible;
        }
    }

    if (visible == 0) return false;

    out_min->x = screen_min_x;
    out_min->y = screen_min_y;
    out_max->x = screen_max_x;
    out_max->y = screen_max_y;
    return true;
}
