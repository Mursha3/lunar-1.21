#pragma once
#include "../../../include/math_types.hpp"
#include "../../core/api_resolver.hpp"
#include "../../core/config.hpp"

class ESPRenderer {
public:
    static bool initialize();
    static void cleanup();
    static void draw_entity(const EntityData& entity, const Vec2& screen_min, const Vec2& screen_max);
    static void draw_box(float x, float y, float w, float h, const float color[4]);
    static void draw_rect_filled(float x, float y, float w, float h, const float color[4]);
    static void draw_health_bar(float x, float y, float h, float pct);
    static void draw_tracer(float x1, float y1, float x2, float y2, const float color[4]);
    static void draw_text(float x, float y, const char* text, const float color[4]);
    static void setup_ortho(int width, int height);
    static void restore_state();

    static bool is_shader_mode() { return use_shader_renderer; }
    static void set_screen_size(int w, int h) { screen_width = w; screen_height = h; }

private:
    static bool use_shader_renderer;
    static bool renderer_initialized;

    static unsigned int shader_program;
    static unsigned int vao;
    static unsigned int vbo;
    static int          uniform_proj;
    static int          uniform_color;

    static bool init_shader_renderer();
    static void cleanup_shader_renderer();
    static void draw_lines_shader(const float* vertices, int vertex_count, const float color[4], int width, int height);
    static void draw_triangles_shader(const float* vertices, int vertex_count, const float color[4], int width, int height);

    static void draw_box_immediate(float x, float y, float w, float h, const float color[4]);
    static void draw_line_immediate(float x1, float y1, float x2, float y2, const float color[4]);

    static int  screen_width;
    static int  screen_height;
};

extern const uint8_t FONT_DATA[768];
