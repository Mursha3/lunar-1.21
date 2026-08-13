#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

class Overlay {
public:
    bool create(HINSTANCE instance);
    void show();
    void hide();
    void toggle();
    void update_fps(int fps);
    void destroy();
    bool is_visible() const;

    static LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

private:
    static Overlay* instance_ptr;
    HWND   hwnd    = nullptr;
    bool   visible = false;
    int    fps     = 0;
    UINT_PTR timer_id = 0;

    void on_paint(HDC hdc);
};
