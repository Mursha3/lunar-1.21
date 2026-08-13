#include "dashboard.hpp"
#include <cstdio>

Dashboard* Dashboard::instance_ptr = nullptr;

bool Dashboard::create(HINSTANCE instance, int cmd_show) {
    instance_ptr = this;

    WNDCLASSEXW wc = {};
    wc.cbSize        = sizeof(wc);
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = wnd_proc;
    wc.hInstance      = instance;
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(30, 30, 40));
    wc.lpszClassName = L"PerfMonitorClass";
    wc.hIcon         = LoadIcon(nullptr, IDI_APPLICATION);

    RegisterClassExW(&wc);

    int screen_w = GetSystemMetrics(SM_CXSCREEN);
    int screen_h = GetSystemMetrics(SM_CYSCREEN);
    int win_w = 480, win_h = 420;
    int pos_x = (screen_w - win_w) / 2;
    int pos_y = (screen_h - win_h) / 2;

    hwnd = CreateWindowExW(
        0, L"PerfMonitorClass", L"PerfMonitor v2.1",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        pos_x, pos_y, win_w, win_h,
        nullptr, nullptr, instance, nullptr
    );

    if (!hwnd) return false;

    ShowWindow(hwnd, cmd_show);
    UpdateWindow(hwnd);

    timer_id = SetTimer(hwnd, 1, 500, nullptr);

    return true;
}

void Dashboard::set_perf_monitor(PerfMonitor* monitor) { perf = monitor; }
void Dashboard::set_process_enum(ProcessEnumerator* enumerator) { proc_enum = enumerator; }
void Dashboard::set_injection_status(InjectionStatus status) { injection_status = status; InvalidateRect(hwnd, nullptr, TRUE); }
HWND Dashboard::get_hwnd() const { return hwnd; }

LRESULT CALLBACK Dashboard::wnd_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            if (instance_ptr) instance_ptr->on_paint(hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_TIMER:
            if (instance_ptr) instance_ptr->on_timer();
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, msg, wparam, lparam);
}

void Dashboard::on_timer() {
    if (perf) perf->update();
    InvalidateRect(hwnd, nullptr, FALSE);
}

void Dashboard::draw_stat(HDC hdc, int x, int y, const wchar_t* label, const wchar_t* value, COLORREF color) {
    SetTextColor(hdc, RGB(180, 180, 200));
    SetBkMode(hdc, TRANSPARENT);
    TextOutW(hdc, x, y, label, static_cast<int>(wcslen(label)));
    SetTextColor(hdc, color);
    TextOutW(hdc, x + 120, y, value, static_cast<int>(wcslen(value)));
}

void Dashboard::draw_status_dot(HDC hdc, int x, int y, InjectionStatus status) {
    COLORREF color;
    const wchar_t* text;
    switch (status) {
        case InjectionStatus::Active:    color = RGB(80, 220, 80);  text = L"Active";  break;
        case InjectionStatus::Searching: color = RGB(220, 200, 50); text = L"Waiting"; break;
        case InjectionStatus::Injecting: color = RGB(220, 200, 50); text = L"Waiting"; break;
        case InjectionStatus::Error:     color = RGB(220, 50, 50);  text = L"Error";   break;
        default:                         color = RGB(220, 200, 50); text = L"Waiting"; break;
    }

    HBRUSH brush = CreateSolidBrush(color);
    HBRUSH old = static_cast<HBRUSH>(SelectObject(hdc, brush));
    Ellipse(hdc, x, y, x + 12, y + 12);
    SelectObject(hdc, old);
    DeleteObject(brush);

    SetTextColor(hdc, RGB(180, 180, 200));
    SetBkMode(hdc, TRANSPARENT);
    wchar_t status_str[64];
    wsprintfW(status_str, L"Status: %s", text);
    TextOutW(hdc, x + 18, y - 1, status_str, static_cast<int>(wcslen(status_str)));
}

void Dashboard::on_paint(HDC hdc) {
    RECT client;
    GetClientRect(hwnd, &client);

    HDC mem_dc = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, client.right, client.bottom);
    HBITMAP old_bmp = static_cast<HBITMAP>(SelectObject(mem_dc, bmp));

    HBRUSH bg = CreateSolidBrush(RGB(30, 30, 40));
    FillRect(mem_dc, &client, bg);
    DeleteObject(bg);

    HFONT title_font = CreateFontW(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    HFONT body_font = CreateFontW(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

    SelectObject(mem_dc, title_font);
    SetTextColor(mem_dc, RGB(100, 180, 255));
    SetBkMode(mem_dc, TRANSPARENT);
    TextOutW(mem_dc, 20, 15, L"PerfMonitor v2.1", 16);

    HPEN sep = CreatePen(PS_SOLID, 1, RGB(60, 60, 80));
    HPEN old_pen = static_cast<HPEN>(SelectObject(mem_dc, sep));
    MoveToEx(mem_dc, 20, 42, nullptr);
    LineTo(mem_dc, client.right - 20, 42);
    SelectObject(mem_dc, old_pen);
    DeleteObject(sep);

    SelectObject(mem_dc, body_font);

    int y = 55;
    wchar_t buf[64];

    if (perf) {
        swprintf(buf, 64, L"%.1f%%", perf->get_cpu_usage());
        draw_stat(mem_dc, 20, y, L"CPU Usage:", buf, RGB(100, 220, 100));
        y += 22;

        if (perf->get_gpu_usage() >= 0) {
            swprintf(buf, 64, L"%.1f%%", perf->get_gpu_usage());
        } else {
            swprintf(buf, 64, L"N/A");
        }
        draw_stat(mem_dc, 20, y, L"GPU Usage:", buf, RGB(100, 200, 255));
        y += 22;

        swprintf(buf, 64, L"%.2f GB", perf->get_ram_usage_gb());
        draw_stat(mem_dc, 20, y, L"RAM Usage:", buf, RGB(255, 200, 100));
        y += 22;

        swprintf(buf, 64, L"%d", perf->get_fps());
        draw_stat(mem_dc, 20, y, L"FPS:", buf, RGB(100, 255, 100));
        y += 22;

        if (perf->get_temperature() >= 0) {
            swprintf(buf, 64, L"%.0f C", perf->get_temperature());
        } else {
            swprintf(buf, 64, L"N/A");
        }
        draw_stat(mem_dc, 20, y, L"Temperature:", buf, RGB(255, 150, 100));
        y += 30;
    }

    sep = CreatePen(PS_SOLID, 1, RGB(60, 60, 80));
    old_pen = static_cast<HPEN>(SelectObject(mem_dc, sep));
    MoveToEx(mem_dc, 20, y, nullptr);
    LineTo(mem_dc, client.right - 20, y);
    SelectObject(mem_dc, old_pen);
    DeleteObject(sep);
    y += 10;

    SetTextColor(mem_dc, RGB(150, 150, 180));
    TextOutW(mem_dc, 20, y, L"Top Processes (by memory):", 26);
    y += 20;

    if (proc_enum) {
        auto procs = proc_enum->enumerate(5);
        for (auto& p : procs) {
            swprintf(buf, 64, L"%-20s  %4zu MB", p.name.c_str(), p.memory_mb);
            SetTextColor(mem_dc, RGB(200, 200, 210));
            TextOutW(mem_dc, 30, y, buf, static_cast<int>(wcslen(buf)));
            y += 18;
        }
    }

    draw_status_dot(mem_dc, client.right - 140, client.bottom - 30, injection_status);

    BitBlt(hdc, 0, 0, client.right, client.bottom, mem_dc, 0, 0, SRCCOPY);

    SelectObject(mem_dc, old_bmp);
    DeleteObject(bmp);
    DeleteObject(title_font);
    DeleteObject(body_font);
    DeleteDC(mem_dc);
}
