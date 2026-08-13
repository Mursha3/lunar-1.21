#pragma once
#include "pic_runtime.hpp"

struct Vec2 {
    float x, y;
};

struct Vec3 {
    float x, y, z;
};

struct Matrix4x4 {
    float m[16];
};

struct BoundingBox {
    double min_x, min_y, min_z;
    double max_x, max_y, max_z;
};

enum EntityType : int {
    ENTITY_PLAYER   = 0,
    ENTITY_HOSTILE  = 1,
    ENTITY_FRIENDLY = 2,
    ENTITY_ITEM     = 3,
    ENTITY_OTHER    = 4
};

struct EntityData {
    Vec3        position;
    Vec3        last_position;
    BoundingBox bounding_box;
    float       health;
    float       max_health;
    EntityType  entity_type;
    char        name[64];
    bool        is_player;
    bool        is_hostile;
    bool        is_teammate;
    float       distance;
};

inline Vec3 vec3_sub(const Vec3& a, const Vec3& b) {
    return { a.x - b.x, a.y - b.y, a.z - b.z };
}

inline Vec3 vec3_add(const Vec3& a, const Vec3& b) {
    return { a.x + b.x, a.y + b.y, a.z + b.z };
}

inline float vec3_length_sq(const Vec3& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

inline float fast_sqrt(float x) {
    if (x <= 0.0f) return 0.0f;
    float guess = x * 0.5f;
    for (int i = 0; i < 8; ++i) {
        guess = (guess + x / guess) * 0.5f;
    }
    return guess;
}

inline float vec3_length(const Vec3& v) {
    return fast_sqrt(vec3_length_sq(v));
}

inline float vec3_distance(const Vec3& a, const Vec3& b) {
    return vec3_length(vec3_sub(a, b));
}

inline void matrix_multiply(const float* a, const float* b, float* out) {
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k) {
                sum += a[row * 4 + k] * b[k * 4 + col];
            }
            out[row * 4 + col] = sum;
        }
    }
}

inline void matrix_vec4_multiply(const float* mat, const float* vec, float* out) {
    for (int row = 0; row < 4; ++row) {
        out[row] = 0.0f;
        for (int col = 0; col < 4; ++col) {
            out[row] += mat[row * 4 + col] * vec[col];
        }
    }
}
