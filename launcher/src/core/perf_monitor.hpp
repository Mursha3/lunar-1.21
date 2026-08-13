#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <pdh.h>

class PerfMonitor {
public:
    bool  initialize();
    void  update();
    float get_cpu_usage() const;
    float get_gpu_usage() const;
    float get_ram_usage_gb() const;
    int   get_fps() const;
    float get_temperature() const;
    void  cleanup();

    void  increment_frame();

private:
    PDH_HQUERY   query_handle = nullptr;
    PDH_HCOUNTER cpu_counter  = nullptr;
    PDH_HCOUNTER gpu_counter  = nullptr;

    float cpu_usage    = 0.0f;
    float gpu_usage    = -1.0f;
    float ram_usage_gb = 0.0f;
    float temperature  = -1.0f;

    int   frame_count     = 0;
    int   current_fps     = 0;
    DWORD last_fps_time   = 0;
};
