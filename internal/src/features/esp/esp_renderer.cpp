#include "esp_renderer.hpp"
#include "../../core/memory_manager.hpp"

bool         ESPRenderer::use_shader_renderer    = false;
bool         ESPRenderer::renderer_initialized   = false;
unsigned int ESPRenderer::shader_program         = 0;
unsigned int ESPRenderer::vao                    = 0;
unsigned int ESPRenderer::vbo                    = 0;
int          ESPRenderer::uniform_proj           = -1;
int          ESPRenderer::uniform_color          = -1;
int          ESPRenderer::screen_width           = 0;
int          ESPRenderer::screen_height          = 0;

const uint8_t FONT_DATA[768] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x18,0x18,0x18,0x18,0x18,0x00,0x18,0x00,
    0x6C,0x6C,0x00,0x00,0x00,0x00,0x00,0x00,
    0x6C,0xFE,0x6C,0x6C,0xFE,0x6C,0x00,0x00,
    0x18,0x7E,0x58,0x7C,0x1A,0x7E,0x18,0x00,
    0x62,0x66,0x0C,0x18,0x30,0x66,0x46,0x00,
    0x38,0x6C,0x38,0x76,0xDC,0xCC,0x76,0x00,
    0x18,0x18,0x30,0x00,0x00,0x00,0x00,0x00,
    0x0C,0x18,0x30,0x30,0x30,0x18,0x0C,0x00,
    0x30,0x18,0x0C,0x0C,0x0C,0x18,0x30,0x00,
    0x00,0x66,0x3C,0xFF,0x3C,0x66,0x00,0x00,
    0x00,0x18,0x18,0x7E,0x18,0x18,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x30,
    0x00,0x00,0x00,0x7E,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x00,
    0x02,0x06,0x0C,0x18,0x30,0x60,0x40,0x00,
    0x3C,0x66,0x6E,0x7E,0x76,0x66,0x3C,0x00,
    0x18,0x38,0x18,0x18,0x18,0x18,0x7E,0x00,
    0x3C,0x66,0x06,0x0C,0x18,0x30,0x7E,0x00,
    0x3C,0x66,0x06,0x1C,0x06,0x66,0x3C,0x00,
    0x0C,0x1C,0x3C,0x6C,0x7E,0x0C,0x0C,0x00,
    0x7E,0x60,0x7C,0x06,0x06,0x66,0x3C,0x00,
    0x1C,0x30,0x60,0x7C,0x66,0x66,0x3C,0x00,
    0x7E,0x06,0x0C,0x18,0x30,0x30,0x30,0x00,
    0x3C,0x66,0x66,0x3C,0x66,0x66,0x3C,0x00,
    0x3C,0x66,0x66,0x3E,0x06,0x0C,0x38,0x00,
    0x00,0x00,0x18,0x00,0x00,0x18,0x00,0x00,
    0x00,0x00,0x18,0x00,0x00,0x18,0x18,0x30,
    0x06,0x0C,0x18,0x30,0x18,0x0C,0x06,0x00,
    0x00,0x00,0x7E,0x00,0x7E,0x00,0x00,0x00,
    0x60,0x30,0x18,0x0C,0x18,0x30,0x60,0x00,
    0x3C,0x66,0x0C,0x18,0x18,0x00,0x18,0x00,
    0x3C,0x66,0x6E,0x6A,0x6E,0x60,0x3E,0x00,
    0x18,0x3C,0x66,0x66,0x7E,0x66,0x66,0x00,
    0x7C,0x66,0x66,0x7C,0x66,0x66,0x7C,0x00,
    0x3C,0x66,0x60,0x60,0x60,0x66,0x3C,0x00,
    0x78,0x6C,0x66,0x66,0x66,0x6C,0x78,0x00,
    0x7E,0x60,0x60,0x7C,0x60,0x60,0x7E,0x00,
    0x7E,0x60,0x60,0x7C,0x60,0x60,0x60,0x00,
    0x3C,0x66,0x60,0x6E,0x66,0x66,0x3E,0x00,
    0x66,0x66,0x66,0x7E,0x66,0x66,0x66,0x00,
    0x3C,0x18,0x18,0x18,0x18,0x18,0x3C,0x00,
    0x1E,0x0C,0x0C,0x0C,0x6C,0x6C,0x38,0x00,
    0x66,0x6C,0x78,0x70,0x78,0x6C,0x66,0x00,
    0x60,0x60,0x60,0x60,0x60,0x60,0x7E,0x00,
    0xC6,0xEE,0xFE,0xD6,0xC6,0xC6,0xC6,0x00,
    0x66,0x76,0x7E,0x7E,0x6E,0x66,0x66,0x00,
    0x3C,0x66,0x66,0x66,0x66,0x66,0x3C,0x00,
    0x7C,0x66,0x66,0x7C,0x60,0x60,0x60,0x00,
    0x3C,0x66,0x66,0x66,0x6A,0x6C,0x36,0x00,
    0x7C,0x66,0x66,0x7C,0x6C,0x66,0x66,0x00,
    0x3C,0x66,0x60,0x3C,0x06,0x66,0x3C,0x00,
    0x7E,0x18,0x18,0x18,0x18,0x18,0x18,0x00,
    0x66,0x66,0x66,0x66,0x66,0x66,0x3C,0x00,
    0x66,0x66,0x66,0x66,0x66,0x3C,0x18,0x00,
    0xC6,0xC6,0xC6,0xD6,0xFE,0xEE,0xC6,0x00,
    0x66,0x66,0x3C,0x18,0x3C,0x66,0x66,0x00,
    0x66,0x66,0x66,0x3C,0x18,0x18,0x18,0x00,
    0x7E,0x06,0x0C,0x18,0x30,0x60,0x7E,0x00,
    0x3C,0x30,0x30,0x30,0x30,0x30,0x3C,0x00,
    0x40,0x60,0x30,0x18,0x0C,0x06,0x02,0x00,
    0x3C,0x0C,0x0C,0x0C,0x0C,0x0C,0x3C,0x00,
    0x18,0x3C,0x66,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xFF,
    0x30,0x18,0x0C,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x3C,0x06,0x3E,0x66,0x3E,0x00,
    0x60,0x60,0x7C,0x66,0x66,0x66,0x7C,0x00,
    0x00,0x00,0x3C,0x66,0x60,0x66,0x3C,0x00,
    0x06,0x06,0x3E,0x66,0x66,0x66,0x3E,0x00,
    0x00,0x00,0x3C,0x66,0x7E,0x60,0x3C,0x00,
    0x1C,0x30,0x7C,0x30,0x30,0x30,0x30,0x00,
    0x00,0x00,0x3E,0x66,0x66,0x3E,0x06,0x3C,
    0x60,0x60,0x7C,0x66,0x66,0x66,0x66,0x00,
    0x18,0x00,0x38,0x18,0x18,0x18,0x3C,0x00,
    0x0C,0x00,0x1C,0x0C,0x0C,0x0C,0x6C,0x38,
    0x60,0x60,0x66,0x6C,0x78,0x6C,0x66,0x00,
    0x38,0x18,0x18,0x18,0x18,0x18,0x3C,0x00,
    0x00,0x00,0xEC,0xFE,0xD6,0xC6,0xC6,0x00,
    0x00,0x00,0x7C,0x66,0x66,0x66,0x66,0x00,
    0x00,0x00,0x3C,0x66,0x66,0x66,0x3C,0x00,
    0x00,0x00,0x7C,0x66,0x66,0x7C,0x60,0x60,
    0x00,0x00,0x3E,0x66,0x66,0x3E,0x06,0x06,
    0x00,0x00,0x7C,0x66,0x60,0x60,0x60,0x00,
    0x00,0x00,0x3E,0x60,0x3C,0x06,0x7C,0x00,
    0x30,0x30,0x7C,0x30,0x30,0x30,0x1C,0x00,
    0x00,0x00,0x66,0x66,0x66,0x66,0x3E,0x00,
    0x00,0x00,0x66,0x66,0x66,0x3C,0x18,0x00,
    0x00,0x00,0xC6,0xD6,0xFE,0xEE,0xC6,0x00,
    0x00,0x00,0x66,0x3C,0x18,0x3C,0x66,0x00,
    0x00,0x00,0x66,0x66,0x66,0x3E,0x06,0x3C,
    0x00,0x00,0x7E,0x0C,0x18,0x30,0x7E,0x00,
};

static void make_ortho_matrix(float left, float right, float bottom, float top, float near_val, float far_val, float* out) {
    memset(out, 0, 16 * sizeof(float));
    out[0]  =  2.0f / (right - left);
    out[5]  =  2.0f / (top - bottom);
    out[10] = -2.0f / (far_val - near_val);
    out[12] = -(right + left) / (right - left);
    out[13] = -(top + bottom) / (top - bottom);
    out[14] = -(far_val + near_val) / (far_val - near_val);
    out[15] = 1.0f;
}

bool ESPRenderer::init_shader_renderer() {
    auto& gl = ApiResolver::api;
    if (!gl.gl_create_shader || !gl.gl_create_program || !gl.gl_gen_vertex_arrays) return false;

    const char* vert_src =
        "#version 330 core\n"
        "layout(location=0) in vec2 aPos;\n"
        "uniform mat4 uProj;\n"
        "void main(){gl_Position=uProj*vec4(aPos,0.0,1.0);}\n";

    const char* frag_src =
        "#version 330 core\n"
        "uniform vec4 uColor;\n"
        "out vec4 FragColor;\n"
        "void main(){FragColor=uColor;}\n";

    unsigned int vs = gl.gl_create_shader(GL_VERTEX_SHADER);
    gl.gl_shader_source(vs, 1, &vert_src, nullptr);
    gl.gl_compile_shader(vs);
    int success = 0;
    gl.gl_get_shaderiv(vs, GL_COMPILE_STATUS, &success);
    if (!success) { gl.gl_delete_shader(vs); return false; }

    unsigned int fs = gl.gl_create_shader(GL_FRAGMENT_SHADER);
    gl.gl_shader_source(fs, 1, &frag_src, nullptr);
    gl.gl_compile_shader(fs);
    gl.gl_get_shaderiv(fs, GL_COMPILE_STATUS, &success);
    if (!success) { gl.gl_delete_shader(vs); gl.gl_delete_shader(fs); return false; }

    shader_program = gl.gl_create_program();
    gl.gl_attach_shader(shader_program, vs);
    gl.gl_attach_shader(shader_program, fs);
    gl.gl_link_program(shader_program);

    gl.gl_delete_shader(vs);
    gl.gl_delete_shader(fs);

    uniform_proj  = gl.gl_get_uniform_location(shader_program, "uProj");
    uniform_color = gl.gl_get_uniform_location(shader_program, "uColor");

    gl.gl_gen_vertex_arrays(1, &vao);
    gl.gl_gen_buffers(1, &vbo);

    return true;
}

void ESPRenderer::cleanup_shader_renderer() {
    auto& gl = ApiResolver::api;
    if (shader_program && gl.gl_delete_program) gl.gl_delete_program(shader_program);
    if (vao && gl.gl_delete_vertex_arrays) gl.gl_delete_vertex_arrays(1, &vao);
    if (vbo && gl.gl_delete_buffers) gl.gl_delete_buffers(1, &vbo);
    shader_program = 0; vao = 0; vbo = 0;
}

bool ESPRenderer::initialize() {
    if (renderer_initialized) return true;

    auto& gl = ApiResolver::api;
    use_shader_renderer = false;

    if (gl.gl_create_shader && gl.gl_gen_vertex_arrays) {
        if (init_shader_renderer()) {
            use_shader_renderer = true;
        }
    }

    renderer_initialized = true;
    return true;
}

void ESPRenderer::cleanup() {
    if (use_shader_renderer) cleanup_shader_renderer();
    renderer_initialized = false;
}

void ESPRenderer::draw_lines_shader(const float* vertices, int vertex_count, const float color[4], int width, int height) {
    auto& gl = ApiResolver::api;

    gl.gl_use_program(shader_program);

    float ortho[16];
    make_ortho_matrix(0.0f, static_cast<float>(width), static_cast<float>(height), 0.0f, -1.0f, 1.0f, ortho);
    gl.gl_uniform_matrix4fv(uniform_proj, 1, GL_FALSE, ortho);
    gl.gl_uniform4f(uniform_color, color[0], color[1], color[2], color[3]);

    gl.gl_bind_vertex_array(vao);
    gl.gl_bind_buffer(GL_ARRAY_BUFFER, vbo);
    gl.gl_buffer_data(GL_ARRAY_BUFFER, vertex_count * 2 * sizeof(float), vertices, GL_DYNAMIC_DRAW);
    gl.gl_vertex_attrib_pointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    gl.gl_enable_vertex_attrib_array(0);

    gl.gl_draw_arrays(GL_LINES, 0, vertex_count);

    gl.gl_bind_vertex_array(0);
    gl.gl_use_program(0);
}

void ESPRenderer::draw_triangles_shader(const float* vertices, int vertex_count, const float color[4], int width, int height) {
    auto& gl = ApiResolver::api;

    gl.gl_use_program(shader_program);

    float ortho[16];
    make_ortho_matrix(0.0f, static_cast<float>(width), static_cast<float>(height), 0.0f, -1.0f, 1.0f, ortho);
    gl.gl_uniform_matrix4fv(uniform_proj, 1, GL_FALSE, ortho);
    gl.gl_uniform4f(uniform_color, color[0], color[1], color[2], color[3]);

    gl.gl_bind_vertex_array(vao);
    gl.gl_bind_buffer(GL_ARRAY_BUFFER, vbo);
    gl.gl_buffer_data(GL_ARRAY_BUFFER, vertex_count * 2 * sizeof(float), vertices, GL_DYNAMIC_DRAW);
    gl.gl_vertex_attrib_pointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    gl.gl_enable_vertex_attrib_array(0);

    gl.gl_draw_arrays(GL_TRIANGLES, 0, vertex_count);

    gl.gl_bind_vertex_array(0);
    gl.gl_use_program(0);
}

void ESPRenderer::draw_box_immediate(float x, float y, float w, float h, const float color[4]) {
    auto& gl = ApiResolver::api;
    gl.gl_color4f(color[0], color[1], color[2], color[3]);
    gl.gl_begin(GL_LINE_LOOP);
    gl.gl_vertex2f(x, y);
    gl.gl_vertex2f(x + w, y);
    gl.gl_vertex2f(x + w, y + h);
    gl.gl_vertex2f(x, y + h);
    gl.gl_end();
}

void ESPRenderer::draw_line_immediate(float x1, float y1, float x2, float y2, const float color[4]) {
    auto& gl = ApiResolver::api;
    gl.gl_color4f(color[0], color[1], color[2], color[3]);
    gl.gl_begin(GL_LINES);
    gl.gl_vertex2f(x1, y1);
    gl.gl_vertex2f(x2, y2);
    gl.gl_end();
}

void ESPRenderer::setup_ortho(int width, int height) {
    screen_width = width;
    screen_height = height;
    auto& gl = ApiResolver::api;

    if (!use_shader_renderer) {
        gl.gl_push_attrib(GL_ALL_ATTRIB_BITS);
        gl.gl_push_matrix();
        gl.gl_matrix_mode(GL_PROJECTION);
        gl.gl_push_matrix();
        gl.gl_load_identity();
        gl.gl_ortho(0.0, static_cast<double>(width), static_cast<double>(height), 0.0, -1.0, 1.0);
        gl.gl_matrix_mode(GL_MODELVIEW);
        gl.gl_load_identity();
    }

    gl.gl_disable(GL_DEPTH_TEST);
    gl.gl_disable(GL_TEXTURE_2D);
    gl.gl_enable(GL_BLEND);
    gl.gl_blend_func(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    gl.gl_line_width(Config::settings.esp_line_width);
}

void ESPRenderer::restore_state() {
    auto& gl = ApiResolver::api;

    if (!use_shader_renderer) {
        gl.gl_matrix_mode(GL_PROJECTION);
        gl.gl_pop_matrix();
        gl.gl_matrix_mode(GL_MODELVIEW);
        gl.gl_pop_matrix();
        gl.gl_pop_attrib();
    } else {
        gl.gl_enable(GL_DEPTH_TEST);
    }
}

void ESPRenderer::draw_rect_filled(float x, float y, float w, float h, const float color[4]) {
    if (use_shader_renderer) {
        float verts[] = {
            x,   y,       x+w, y,       x+w, y+h,
            x,   y,       x+w, y+h,     x,   y+h
        };
        draw_triangles_shader(verts, 6, color, screen_width, screen_height);
    } else {
        auto& gl = ApiResolver::api;
        if (!gl.gl_begin) return;
        gl.gl_color4f(color[0], color[1], color[2], color[3]);
        gl.gl_begin(GL_QUADS);
        gl.gl_vertex2f(x,     y);
        gl.gl_vertex2f(x + w, y);
        gl.gl_vertex2f(x + w, y + h);
        gl.gl_vertex2f(x,     y + h);
        gl.gl_end();
    }
}

void ESPRenderer::draw_box(float x, float y, float w, float h, const float color[4]) {
    if (use_shader_renderer) {
        float verts[] = {
            x, y,     x+w, y,
            x+w, y,   x+w, y+h,
            x+w, y+h, x, y+h,
            x, y+h,   x, y
        };
        draw_lines_shader(verts, 8, color, screen_width, screen_height);
    } else {
        draw_box_immediate(x, y, w, h, color);
    }
}

void ESPRenderer::draw_health_bar(float x, float y, float h, float pct) {
    if (pct < 0.0f) pct = 0.0f;
    if (pct > 1.0f) pct = 1.0f;

    float bar_w = 3.0f;
    float bar_x = x - bar_w - 2.0f;
    float bar_h = h * pct;

    float r = 1.0f, g = 1.0f;
    if (pct > 0.5f) { r = 1.0f - (pct - 0.5f) * 2.0f; g = 1.0f; }
    else            { r = 1.0f; g = pct * 2.0f; }

    float bg_color[4] = { 0.2f, 0.2f, 0.2f, 0.6f };
    float hp_color[4] = { r, g, 0.0f, 0.9f };

    if (use_shader_renderer) {
        float bg_verts[] = {
            bar_x, y,             bar_x + bar_w, y,
            bar_x + bar_w, y,     bar_x + bar_w, y + h,
            bar_x + bar_w, y + h, bar_x, y + h,
            bar_x, y + h,         bar_x, y,
            bar_x, y,             bar_x + bar_w, y + h,
            bar_x + bar_w, y,     bar_x, y + h
        };
        draw_triangles_shader(bg_verts, 6, bg_color, screen_width, screen_height);

        float fill_y = y + h - bar_h;
        float fill_verts[] = {
            bar_x, fill_y,               bar_x + bar_w, fill_y,              bar_x + bar_w, y + h,
            bar_x, fill_y,               bar_x + bar_w, y + h,              bar_x, y + h
        };
        draw_triangles_shader(fill_verts, 6, hp_color, screen_width, screen_height);
    } else {
        auto& gl = ApiResolver::api;
        gl.gl_color4f(bg_color[0], bg_color[1], bg_color[2], bg_color[3]);
        gl.gl_begin(GL_QUADS);
        gl.gl_vertex2f(bar_x, y);
        gl.gl_vertex2f(bar_x + bar_w, y);
        gl.gl_vertex2f(bar_x + bar_w, y + h);
        gl.gl_vertex2f(bar_x, y + h);
        gl.gl_end();

        float fill_y = y + h - bar_h;
        gl.gl_color4f(hp_color[0], hp_color[1], hp_color[2], hp_color[3]);
        gl.gl_begin(GL_QUADS);
        gl.gl_vertex2f(bar_x, fill_y);
        gl.gl_vertex2f(bar_x + bar_w, fill_y);
        gl.gl_vertex2f(bar_x + bar_w, y + h);
        gl.gl_vertex2f(bar_x, y + h);
        gl.gl_end();
    }
}

void ESPRenderer::draw_tracer(float x1, float y1, float x2, float y2, const float color[4]) {
    if (use_shader_renderer) {
        float verts[] = { x1, y1, x2, y2 };
        draw_lines_shader(verts, 2, color, screen_width, screen_height);
    } else {
        draw_line_immediate(x1, y1, x2, y2, color);
    }
}

void ESPRenderer::draw_text(float x, float y, const char* text, const float color[4]) {
    if (!text) return;
    auto& gl = ApiResolver::api;
    float cursor_x = x;
    float scale = 1.0f;

    for (int i = 0; text[i]; ++i) {
        int ch = static_cast<uint8_t>(text[i]) - 32;
        if (ch < 0 || ch >= 96) { cursor_x += 6.0f * scale; continue; }

        const uint8_t* glyph = &FONT_DATA[ch * 8];
        for (int row = 0; row < 8; ++row) {
            for (int col = 0; col < 8; ++col) {
                if (glyph[row] & (0x80 >> col)) {
                    float px = cursor_x + col * scale;
                    float py = y + row * scale;
                    if (use_shader_renderer) {
                        float verts[] = {
                            px, py,                  px + scale, py,           px + scale, py + scale,
                            px, py,                  px + scale, py + scale,   px, py + scale
                        };
                        draw_triangles_shader(verts, 6, color, screen_width, screen_height);
                    } else {
                        gl.gl_color4f(color[0], color[1], color[2], color[3]);
                        gl.gl_begin(GL_QUADS);
                        gl.gl_vertex2f(px, py);
                        gl.gl_vertex2f(px + scale, py);
                        gl.gl_vertex2f(px + scale, py + scale);
                        gl.gl_vertex2f(px, py + scale);
                        gl.gl_end();
                    }
                }
            }
        }
        cursor_x += 8.0f * scale;
    }
}

void ESPRenderer::draw_entity(const EntityData& entity, const Vec2& screen_min, const Vec2& screen_max) {
    float box_x = screen_min.x;
    float box_y = screen_min.y;
    float box_w = screen_max.x - screen_min.x;
    float box_h = screen_max.y - screen_min.y;

    if (box_w < 2.0f) box_w = 2.0f;
    if (box_h < 2.0f) box_h = 2.0f;

    const float* color = Config::settings.esp_color_player;
    if (entity.is_teammate)       color = Config::settings.esp_color_friendly;
    else if (entity.is_hostile)   color = Config::settings.esp_color_hostile;

    float rainbow_color[4] = { 0, 0, 0, 1.0f };
    if (Config::settings.rainbow_mode) {
        DWORD tick = ApiResolver::api.get_tick_count();
        float phase = static_cast<float>(tick) * Config::settings.rainbow_speed * 0.001f;
        float r_val = phase;
        while (r_val > 6.0f) r_val -= 6.0f;
        if (r_val < 0.0f) r_val += 6.0f;

        if (r_val < 1.0f)      { rainbow_color[0] = 1.0f;          rainbow_color[1] = r_val;         rainbow_color[2] = 0.0f; }
        else if (r_val < 2.0f) { rainbow_color[0] = 2.0f - r_val;  rainbow_color[1] = 1.0f;          rainbow_color[2] = 0.0f; }
        else if (r_val < 3.0f) { rainbow_color[0] = 0.0f;          rainbow_color[1] = 1.0f;          rainbow_color[2] = r_val - 2.0f; }
        else if (r_val < 4.0f) { rainbow_color[0] = 0.0f;          rainbow_color[1] = 4.0f - r_val;  rainbow_color[2] = 1.0f; }
        else if (r_val < 5.0f) { rainbow_color[0] = r_val - 4.0f;  rainbow_color[1] = 0.0f;          rainbow_color[2] = 1.0f; }
        else                   { rainbow_color[0] = 1.0f;          rainbow_color[1] = 0.0f;          rainbow_color[2] = 6.0f - r_val; }
        color = rainbow_color;
    }

    if (Config::settings.esp_box) {
        draw_box(box_x, box_y, box_w, box_h, color);
    }

    if (Config::settings.esp_health && entity.max_health > 0.0f) {
        float pct = entity.health / entity.max_health;
        draw_health_bar(box_x, box_y, box_h, pct);
    }

    if (Config::settings.esp_distance) {
        char dist_str[16];
        int dist_int = static_cast<int>(entity.distance);
        int pos = 0;
        if (dist_int == 0) { dist_str[pos++] = '0'; }
        else {
            char tmp[12]; int tc = 0;
            while (dist_int > 0) { tmp[tc++] = '0' + (dist_int % 10); dist_int /= 10; }
            for (int j = tc - 1; j >= 0; --j) dist_str[pos++] = tmp[j];
        }
        dist_str[pos++] = 'm';
        dist_str[pos] = 0;
        float white[4] = { 1.0f, 1.0f, 1.0f, 0.9f };
        draw_text(box_x, box_y + box_h + 2.0f, dist_str, white);
    }

    if (Config::settings.esp_tracer) {
        float center_x = static_cast<float>(screen_width) / 2.0f;
        float center_y = static_cast<float>(screen_height);
        draw_tracer(center_x, center_y, box_x + box_w / 2.0f, box_y + box_h, color);
    }
}
