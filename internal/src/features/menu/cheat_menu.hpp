#pragma once
#include "../../core/api_resolver.hpp"
#include "../../core/config.hpp"

struct MenuItem {
    const char* label;
    enum ItemType { TOGGLE, SLIDER_FLOAT, SLIDER_INT, CATEGORY } type;
    bool*  bool_ptr;
    float* float_ptr;
    int*   int_ptr;
    float  min_val;
    float  max_val;
    float  step;
};

class CheatMenu {
public:
    static bool  visible;
    static int   selected_index;
    static int   scroll_offset;

    static void  initialize();
    static void  toggle();
    static void  render(int screen_width, int screen_height);
    static void  handle_input();
    static void  cleanup();

private:
    static MenuItem items[];
    static int      item_count;
    static bool     initialized;
    static uint32_t last_input_time;
    static bool     key_states[256];

    static bool key_pressed(int vk);
    static void draw_background(float x, float y, float w, float h, const float color[4]);
    static void draw_text_line(float x, float y, const char* text, const float color[4]);
    static void draw_checkbox(float x, float y, bool checked, const float color[4]);
    static void draw_slider(float x, float y, float w, float value, float min_val, float max_val, const float color[4]);

    static void int_to_str(int val, char* buf, int buf_size);
    static void float_to_str(float val, char* buf, int buf_size, int decimals);
};
