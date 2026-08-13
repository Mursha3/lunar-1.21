#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "../core/perf_monitor.hpp"
#include "../core/process_enum.hpp"

enum class InjectionStatus {
    Waiting,
    Searching,
    Injecting,
    Active,
    Error
};

class Dashboard {
public:
    bool create(HINSTANCE instance, int cmd_show);
    void set_perf_monitor(PerfMonitor* monitor);
    void set_process_enum(ProcessEnumerator* enumerator);
    void set_injection_status(InjectionStatus status);
    HWND get_hwnd() const;

    static LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

private:
    static Dashboard* instance_ptr;
    HWND              hwnd            = nullptr;
    PerfMonitor*      perf            = nullptr;
    ProcessEnumerator* proc_enum      = nullptr;
    InjectionStatus   injection_status = InjectionStatus::Waiting;
    UINT_PTR          timer_id        = 0;

    void on_paint(HDC hdc);
    void on_timer();

    void draw_stat(HDC hdc, int x, int y, const wchar_t* label, const wchar_t* value, COLORREF color);
    void draw_status_dot(HDC hdc, int x, int y, InjectionStatus status);
};
