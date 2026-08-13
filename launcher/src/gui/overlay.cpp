#include "overlay.hpp"
#include <cstdio>

Overlay* Overlay::instance_ptr = nullptr;

bool Overlay::create(HINSTANCE instance) {
    instance_ptr = this;

    WNDCLASSEXW wc = {};
    wc.cbSize        = sizeof(wc);
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = wnd_proc;
    wc.hInstance      = instance;
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = nullptr;
    wc.lpszClassName = L"PerfOverlayClass";

    RegisterClassExW(&wc);

    int screen_w = GetSystemMetrics(SM_CXSCREEN);

    hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW,
        L"PerfOverlayClass", L"",
        WS_POPUP,
        10, 10, 120, 30,
        nullptr, nullptr, instance, nullptr
    );

    if (!hwnd) return false;

    SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 200, LWA_ALPHA);

    timer_id = SetTimer(hwnd, 2, 250, nullptr);

    return true;
}

void Overlay::show() {
    ShowWindow(hwnd, SW_SHOWNA);
    visible = true;
}

void Overlay::hide() {
    ShowWindow(hwnd, SW_HIDE);
    visible = false;
}

void Overlay::toggle() {
    if (visible) hide();
    else show();
}

bool Overlay::is_visible() const { return visible; }

void Overlay::update_fps(int new_fps) {
    fps = new_fps;
    if (visible) InvalidateRect(hwnd, nullptr, TRUE);
}

void Overlay::destroy() {
    if (timer_id) KillTimer(hwnd, timer_id);
    if (hwnd) DestroyWindow(hwnd);
    hwnd = nullptr;
}

LRESULT CALLBACK Overlay::wnd_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            if (instance_ptr) instance_ptr->on_paint(hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_TIMER:
            if (instance_ptr && instance_ptr->visible) {
                InvalidateRect(hwnd, nullptr, TRUE);
            }
            return 0;
    }
    return DefWindowProc(hwnd, msg, wparam, lparam);
}

void Overlay::on_paint(HDC hdc) {
    RECT client;
    GetClientRect(hwnd, &client);

    HBRUSH bg = CreateSolidBrush(RGB(20, 20, 30));
    FillRect(hdc, &client, bg);
    DeleteObject(bg);

    HFONT font = CreateFontW(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Consolas");
    HFONT old_font = static_cast<HFONT>(SelectObject(hdc, font));

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(100, 255, 100));

    wchar_t buf[32];
    swprintf(buf, 32, L"FPS: %d", fps);
    TextOutW(hdc, 5, 5, buf, static_cast<int>(wcslen(buf)));

    SelectObject(hdc, old_font);
    DeleteObject(font);
}
