#include "cheat_menu.hpp"
#include "../../features/esp/esp_renderer.hpp"
#include "../../core/unload_handler.hpp"

#define VK_INSERT 0x2D
#define VK_UP     0x26
#define VK_DOWN   0x28
#define VK_LEFT   0x25
#define VK_RIGHT  0x27

bool     CheatMenu::visible          = false;
int      CheatMenu::selected_index   = 0;
int      CheatMenu::scroll_offset    = 0;
bool     CheatMenu::initialized      = false;
uint32_t CheatMenu::last_input_time  = 0;
bool     CheatMenu::key_states[256]  = {};

MenuItem CheatMenu::items[] = {
    { "=== ESP ===",            MenuItem::CATEGORY,     nullptr, nullptr, nullptr, 0, 0, 0 },
    { "ESP Enabled",            MenuItem::TOGGLE,       &Config::settings.esp_enabled, nullptr, nullptr, 0, 0, 0 },
    { "Box ESP",                MenuItem::TOGGLE,       &Config::settings.esp_box, nullptr, nullptr, 0, 0, 0 },
    { "Tracers",                MenuItem::TOGGLE,       &Config::settings.esp_tracer, nullptr, nullptr, 0, 0, 0 },
    { "Health Bar",             MenuItem::TOGGLE,       &Config::settings.esp_health, nullptr, nullptr, 0, 0, 0 },
    { "Show Names",             MenuItem::TOGGLE,       &Config::settings.esp_name, nullptr, nullptr, 0, 0, 0 },
    { "Show Distance",          MenuItem::TOGGLE,       &Config::settings.esp_distance, nullptr, nullptr, 0, 0, 0 },
    { "Max Distance",           MenuItem::SLIDER_FLOAT, nullptr, &Config::settings.esp_max_distance, nullptr, 16.0f, 256.0f, 8.0f },
    { "Line Width",             MenuItem::SLIDER_FLOAT, nullptr, &Config::settings.esp_line_width, nullptr, 0.5f, 5.0f, 0.5f },
    { "Rainbow Mode",           MenuItem::TOGGLE,       &Config::settings.rainbow_mode, nullptr, nullptr, 0, 0, 0 },
    { "Rainbow Speed",          MenuItem::SLIDER_FLOAT, nullptr, &Config::settings.rainbow_speed, nullptr, 0.1f, 3.0f, 0.1f },
    { "=== REACH ===",          MenuItem::CATEGORY,     nullptr, nullptr, nullptr, 0, 0, 0 },
    { "Reach Enabled",          MenuItem::TOGGLE,       &Config::settings.reach_enabled, nullptr, nullptr, 0, 0, 0 },
    { "Reach Distance",         MenuItem::SLIDER_FLOAT, nullptr, &Config::settings.reach_distance, nullptr, 3.0f, 6.0f, 0.1f },
    { "=== TRIGGERBOT ===",     MenuItem::CATEGORY,     nullptr, nullptr, nullptr, 0, 0, 0 },
    { "Triggerbot Enabled",     MenuItem::TOGGLE,       &Config::settings.triggerbot_enabled, nullptr, nullptr, 0, 0, 0 },
    { "Clicks Per Second",      MenuItem::SLIDER_INT,   nullptr, nullptr, &Config::settings.triggerbot_cps, 1, 20, 1 },
    { "Min Delay (ms)",         MenuItem::SLIDER_INT,   nullptr, nullptr, &Config::settings.triggerbot_delay_min, 10, 300, 10 },
    { "Max Delay (ms)",         MenuItem::SLIDER_INT,   nullptr, nullptr, &Config::settings.triggerbot_delay_max, 20, 500, 10 },
    { "Miss Rate",              MenuItem::SLIDER_FLOAT, nullptr, &Config::settings.triggerbot_miss_rate, nullptr, 0.0f, 0.3f, 0.01f },
    { "Cooldown (ms)",          MenuItem::SLIDER_INT,   nullptr, nullptr, &Config::settings.triggerbot_cooldown_ms, 0, 1000, 50 },
    { "=== STEALTH ===",        MenuItem::CATEGORY,     nullptr, nullptr, nullptr, 0, 0, 0 },
    { "Streamproof Mode",       MenuItem::TOGGLE,       &Config::settings.streamproof_mode, nullptr, nullptr, 0, 0, 0 },
};

int CheatMenu::item_count = sizeof(CheatMenu::items) / sizeof(CheatMenu::items[0]);

void CheatMenu::initialize() {
    memset(key_states, 0, sizeof(key_states));
    initialized = true;
}

void CheatMenu::toggle() {
    visible = !visible;
}

bool CheatMenu::key_pressed(int vk) {
    if (!ApiResolver::api.get_async_key_state) return false;
    bool down = (ApiResolver::api.get_async_key_state(vk) & 0x8000) != 0;
    bool was_down = key_states[vk & 0xFF];
    key_states[vk & 0xFF] = down;
    return down && !was_down;
}

void CheatMenu::handle_input() {
    if (!initialized) initialize();

    if (key_pressed(VK_INSERT)) {
        toggle();
        return;
    }

    if (!visible) return;

    uint32_t now = ApiResolver::api.get_tick_count();
    if (now - last_input_time < 120) return;

    if (key_pressed(VK_UP)) {
        do {
            selected_index--;
            if (selected_index < 0) selected_index = item_count - 1;
        } while (items[selected_index].type == MenuItem::CATEGORY);
        last_input_time = now;
    }

    if (key_pressed(VK_DOWN)) {
        do {
            selected_index++;
            if (selected_index >= item_count) selected_index = 0;
        } while (items[selected_index].type == MenuItem::CATEGORY);
        last_input_time = now;
    }

    auto& item = items[selected_index];

    if (item.type == MenuItem::TOGGLE) {
        if (key_pressed(VK_RIGHT) || key_pressed(VK_LEFT)) {
            if (item.bool_ptr) *item.bool_ptr = !*item.bool_ptr;
            last_input_time = now;
        }
    }

    if (item.type == MenuItem::SLIDER_FLOAT && item.float_ptr) {
        if (key_pressed(VK_RIGHT)) {
            *item.float_ptr += item.step;
            if (*item.float_ptr > item.max_val) *item.float_ptr = item.max_val;
            last_input_time = now;
        }
        if (key_pressed(VK_LEFT)) {
            *item.float_ptr -= item.step;
            if (*item.float_ptr < item.min_val) *item.float_ptr = item.min_val;
            last_input_time = now;
        }
    }

    if (item.type == MenuItem::SLIDER_INT && item.int_ptr) {
        if (key_pressed(VK_RIGHT)) {
            *item.int_ptr += static_cast<int>(item.step);
            if (*item.int_ptr > static_cast<int>(item.max_val)) *item.int_ptr = static_cast<int>(item.max_val);
            last_input_time = now;
        }
        if (key_pressed(VK_LEFT)) {
            *item.int_ptr -= static_cast<int>(item.step);
            if (*item.int_ptr < static_cast<int>(item.min_val)) *item.int_ptr = static_cast<int>(item.min_val);
            last_input_time = now;
        }
    }
}

void CheatMenu::int_to_str(int val, char* buf, int buf_size) {
    if (buf_size < 2) return;
    bool neg = val < 0;
    if (neg) val = -val;
    char tmp[16];
    int pos = 0;
    if (val == 0) { tmp[pos++] = '0'; }
    else { while (val > 0 && pos < 14) { tmp[pos++] = '0' + (val % 10); val /= 10; } }
    int out = 0;
    if (neg && out < buf_size - 1) buf[out++] = '-';
    for (int i = pos - 1; i >= 0 && out < buf_size - 1; --i) buf[out++] = tmp[i];
    buf[out] = 0;
}

void CheatMenu::float_to_str(float val, char* buf, int buf_size, int decimals) {
    if (buf_size < 4) return;
    bool neg = val < 0.0f;
    if (neg) val = -val;

    int integer_part = static_cast<int>(val);
    float frac = val - static_cast<float>(integer_part);

    int out = 0;
    if (neg && out < buf_size - 1) buf[out++] = '-';

    char int_str[16];
    int_to_str(integer_part, int_str, 16);
    for (int i = 0; int_str[i] && out < buf_size - 1; ++i) buf[out++] = int_str[i];

    if (decimals > 0 && out < buf_size - 1) {
        buf[out++] = '.';
        for (int d = 0; d < decimals && out < buf_size - 1; ++d) {
            frac *= 10.0f;
            int digit = static_cast<int>(frac) % 10;
            buf[out++] = '0' + digit;
        }
    }
    buf[out] = 0;
}

void CheatMenu::draw_background(float x, float y, float w, float h, const float color[4]) {
    ESPRenderer::draw_rect_filled(x, y, w, h, color);
}

void CheatMenu::draw_text_line(float x, float y, const char* text, const float color[4]) {
    ESPRenderer::draw_text(x, y, text, color);
}

void CheatMenu::draw_checkbox(float x, float y, bool checked, const float color[4]) {
    float box_size = 10.0f;
    float border_color[4] = { 0.7f, 0.7f, 0.7f, 1.0f };
    ESPRenderer::draw_box(x, y, box_size, box_size, border_color);
    if (checked) {
        ESPRenderer::draw_rect_filled(x + 2, y + 2, box_size - 4, box_size - 4, color);
    }
}

void CheatMenu::draw_slider(float x, float y, float w, float value, float min_val, float max_val, const float color[4]) {
    float bar_h = 6.0f;
    float bar_y = y + 2.0f;

    float bg_color[4] = { 0.3f, 0.3f, 0.3f, 0.8f };
    ESPRenderer::draw_rect_filled(x, bar_y, w, bar_h, bg_color);

    float pct = 0.0f;
    if (max_val > min_val) pct = (value - min_val) / (max_val - min_val);
    if (pct < 0.0f) pct = 0.0f;
    if (pct > 1.0f) pct = 1.0f;
    float fill_w = w * pct;
    ESPRenderer::draw_rect_filled(x, bar_y, fill_w, bar_h, color);
}

void CheatMenu::render(int screen_width, int screen_height) {
    if (!visible) return;
    if (screen_width <= 0 || screen_height <= 0) return;

    // Ensure ESPRenderer is initialized (it does shader compile lazily).
    // This is idempotent — safe to call every frame.
    ESPRenderer::initialize();
    ESPRenderer::set_screen_size(screen_width, screen_height);

    // setup_ortho enables blend + disables depth. In shader mode it does NOT
    // touch legacy matrix stack, so it's safe on core profile.
    ESPRenderer::setup_ortho(screen_width, screen_height);

    float menu_w = 280.0f;
    float row_h = 16.0f;
    float padding = 8.0f;
    float menu_h = padding * 2.0f + static_cast<float>(item_count) * row_h + 30.0f;
    float menu_x = 20.0f;
    float menu_y = 60.0f;

    float bg[4] = { 0.05f, 0.05f, 0.1f, 0.88f };
    draw_background(menu_x, menu_y, menu_w, menu_h, bg);

    float border[4] = { 0.2f, 0.5f, 1.0f, 0.9f };
    ESPRenderer::draw_box(menu_x, menu_y, menu_w, menu_h, border);

    float title_color[4] = { 0.3f, 0.7f, 1.0f, 1.0f };
    draw_text_line(menu_x + padding, menu_y + padding, "CHRONOS", title_color);

    float header_bar[4] = { 0.15f, 0.35f, 0.7f, 0.7f };
    draw_background(menu_x, menu_y + 20.0f, menu_w, 2.0f, header_bar);

    float content_y = menu_y + 28.0f;
    float label_x = menu_x + padding;
    float value_x = menu_x + menu_w - 100.0f;

    float white[4]      = { 1.0f, 1.0f, 1.0f, 1.0f };
    float gray[4]       = { 0.6f, 0.6f, 0.6f, 1.0f };
    float green[4]      = { 0.2f, 1.0f, 0.4f, 1.0f };
    float red[4]        = { 1.0f, 0.3f, 0.3f, 1.0f };
    float cyan[4]       = { 0.3f, 0.9f, 1.0f, 1.0f };
    float yellow[4]     = { 1.0f, 0.9f, 0.3f, 1.0f };
    float sel_bg[4]     = { 0.15f, 0.25f, 0.45f, 0.6f };
    float cat_color[4]  = { 0.4f, 0.7f, 1.0f, 1.0f };

    for (int i = 0; i < item_count; ++i) {
        float ry = content_y + static_cast<float>(i) * row_h;
        auto& item = items[i];

        if (i == selected_index) {
            draw_background(menu_x + 2.0f, ry - 1.0f, menu_w - 4.0f, row_h, sel_bg);
        }

        if (item.type == MenuItem::CATEGORY) {
            draw_text_line(label_x, ry + 2.0f, item.label, cat_color);
            continue;
        }

        const float* label_color = (i == selected_index) ? white : gray;
        draw_text_line(label_x, ry + 2.0f, item.label, label_color);

        if (item.type == MenuItem::TOGGLE && item.bool_ptr) {
            const float* state_color = *item.bool_ptr ? green : red;
            const char* state_text = *item.bool_ptr ? "ON" : "OFF";
            draw_text_line(value_x + 40.0f, ry + 2.0f, state_text, state_color);
            draw_checkbox(value_x + 20.0f, ry + 2.0f, *item.bool_ptr, green);
        }

        if (item.type == MenuItem::SLIDER_FLOAT && item.float_ptr) {
            char val_str[16];
            float_to_str(*item.float_ptr, val_str, sizeof(val_str), 1);
            draw_text_line(value_x + 55.0f, ry + 2.0f, val_str, cyan);
            draw_slider(value_x, ry + 2.0f, 50.0f, *item.float_ptr, item.min_val, item.max_val, cyan);
        }

        if (item.type == MenuItem::SLIDER_INT && item.int_ptr) {
            char val_str[16];
            int_to_str(*item.int_ptr, val_str, sizeof(val_str));
            draw_text_line(value_x + 55.0f, ry + 2.0f, val_str, yellow);
            draw_slider(value_x, ry + 2.0f, 50.0f, static_cast<float>(*item.int_ptr), item.min_val, item.max_val, yellow);
        }
    }

    float hint_color[4] = { 0.5f, 0.5f, 0.5f, 0.8f };
    float hint_y = content_y + static_cast<float>(item_count) * row_h + 4.0f;
    draw_text_line(label_x, hint_y, "[INS] Toggle  [UP/DN] Nav  [L/R] Edit", hint_color);

    ESPRenderer::restore_state();
}

void CheatMenu::cleanup() {
    visible = false;
    initialized = false;
}
