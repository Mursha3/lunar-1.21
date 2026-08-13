#include "perf_monitor.hpp"
#pragma comment(lib, "pdh.lib")

bool PerfMonitor::initialize() {
    if (PdhOpenQuery(nullptr, 0, &query_handle) != ERROR_SUCCESS) return false;

    PdhAddCounterW(query_handle, L"\\Processor(_Total)\\% Processor Time", 0, &cpu_counter);
    PdhAddCounterW(query_handle, L"\\GPU Engine(*)\\Utilization Percentage", 0, &gpu_counter);

    PdhCollectQueryData(query_handle);
    last_fps_time = GetTickCount();
    return true;
}

void PerfMonitor::update() {
    if (!query_handle) return;
    PdhCollectQueryData(query_handle);

    PDH_FMT_COUNTERVALUE value;
    if (cpu_counter && PdhGetFormattedCounterValue(cpu_counter, PDH_FMT_DOUBLE, nullptr, &value) == ERROR_SUCCESS) {
        cpu_usage = static_cast<float>(value.doubleValue);
    }

    if (gpu_counter && PdhGetFormattedCounterValue(gpu_counter, PDH_FMT_DOUBLE, nullptr, &value) == ERROR_SUCCESS) {
        gpu_usage = static_cast<float>(value.doubleValue);
    } else {
        gpu_usage = -1.0f;
    }

    MEMORYSTATUSEX mem;
    mem.dwLength = sizeof(mem);
    if (GlobalMemoryStatusEx(&mem)) {
        ram_usage_gb = static_cast<float>(mem.ullTotalPhys - mem.ullAvailPhys) / (1024.0f * 1024.0f * 1024.0f);
    }

    DWORD now = GetTickCount();
    DWORD elapsed = now - last_fps_time;
    if (elapsed >= 1000) {
        current_fps = static_cast<int>(frame_count * 1000.0f / elapsed);
        frame_count = 0;
        last_fps_time = now;
    }
}

void PerfMonitor::increment_frame() {
    ++frame_count;
}

float PerfMonitor::get_cpu_usage() const { return cpu_usage; }
float PerfMonitor::get_gpu_usage() const { return gpu_usage; }
float PerfMonitor::get_ram_usage_gb() const { return ram_usage_gb; }
int   PerfMonitor::get_fps() const { return current_fps; }
float PerfMonitor::get_temperature() const { return temperature; }

void PerfMonitor::cleanup() {
    if (query_handle) {
        PdhCloseQuery(query_handle);
        query_handle = nullptr;
    }
}
