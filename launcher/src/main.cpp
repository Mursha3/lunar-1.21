#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "gui/dashboard.hpp"
#include "gui/overlay.hpp"
#include "core/perf_monitor.hpp"
#include "core/process_enum.hpp"
#include "injection/process_finder.hpp"
#include "injection/payload_decrypt.hpp"
#include "injection/injector.hpp"
#include "injection/debug_log.hpp"

static Dashboard         g_dashboard;
static Overlay           g_overlay;
static PerfMonitor       g_perf_monitor;
static ProcessEnumerator g_proc_enum;

static volatile bool g_injection_complete = false;
static volatile bool g_running            = true;
static volatile DWORD g_target_pid        = 0;
static HANDLE        g_worker_thread      = nullptr;

static DWORD WINAPI injection_worker(LPVOID param) {
    (void)param;

    DebugLog::log("worker: started, sleeping 3s");
    Sleep(3000);

    int debug_poll_count = 0;

    while (g_running) {
        if (g_injection_complete) {
            HANDLE check = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, g_target_pid);
            if (!check) {
                DebugLog::log("worker: target process gone, resetting");
                g_injection_complete = false;
                g_target_pid = 0;
                debug_poll_count = 0;
                g_dashboard.set_injection_status(InjectionStatus::Waiting);
                Injector::cleanup_shared_memory(g_target_pid);
            } else {
                CloseHandle(check);

                // Poll debug data from shared memory (first 10 polls, then every 10th)
                if (debug_poll_count < 10 || (debug_poll_count % 10) == 0) {
                    auto* sv = Injector::get_shared_view();
                    if (sv) {
                        uint64_t swap_full = (static_cast<uint64_t>(sv->debug_swap_addr_hi) << 32)
                                           | sv->debug_swap_addr_lo;

                        // Version check — 0xC4520007 means new payload with full debug
                        const char* ver_ok = (sv->debug_module_version == 0xC4520007)
                                             ? "NEW" : "*** OLD PAYLOAD ***";

                        DebugLog::log("DEBUG[%d] ver=0x%X (%s): stage=%u hook_count=%u flags=0x%02X",
                                      debug_poll_count, sv->debug_module_version, ver_ok,
                                      sv->debug_stage, sv->debug_hook_counter, sv->debug_hook_flags);

                        DebugLog::log("  swap_addr=0x%llX install_ok=%u patch_byte=0x%02X relay_type=%u",
                                      swap_full, sv->debug_install_result,
                                      sv->debug_patch_byte, sv->debug_relay_used);

                        DebugLog::log("  gl_profile=%d viewport=%dx%d menu_visible=%s",
                                      sv->debug_gl_profile,
                                      sv->debug_viewport_w, sv->debug_viewport_h,
                                      (sv->debug_hook_flags & 0x20) ? "YES" : "NO");

                        uint32_t f = sv->debug_hook_flags;
                        DebugLog::log("  flags: hook_called=%s gl_ctx=%s glBegin=%s "
                                      "keyState=%s viewport>0=%s glPushAttrib=%s glOrtho=%s",
                                      (f & 0x01) ? "Y" : "N",
                                      (f & 0x02) ? "Y" : "N",
                                      (f & 0x04) ? "Y" : "N",
                                      (f & 0x08) ? "Y" : "N",
                                      (f & 0x10) ? "Y" : "N",
                                      (f & 0x40) ? "Y" : "N",
                                      (f & 0x80) ? "Y" : "N");
                    }
                }
                debug_poll_count++;
            }
            Sleep(2000);
            continue;
        }

        g_dashboard.set_injection_status(InjectionStatus::Searching);

        if (!ProcessFinder::is_minecraft_loaded()) {
            Sleep(2000);
            continue;
        }

        DWORD pid = ProcessFinder::find_javaw();
        if (pid == 0) {
            DebugLog::log("worker: is_minecraft_loaded=true but find_javaw=0 ??");
            Sleep(2000);
            continue;
        }

        DebugLog::log("worker: found javaw.exe PID=%u, decrypting payload...", pid);
        g_dashboard.set_injection_status(InjectionStatus::Injecting);

        auto payload = PayloadDecrypt::decrypt_resource();
        if (payload.empty()) {
            DebugLog::log("worker: decrypt_resource FAILED (empty payload)");
            g_dashboard.set_injection_status(InjectionStatus::Error);
            Sleep(5000);
            continue;
        }

        DebugLog::log("worker: payload decrypted, %zu bytes, injecting...", payload.size());

        bool success = Injector::inject(pid, payload.data(), payload.size());

        SecureZeroMemory(payload.data(), payload.size());

        if (success) {
            DebugLog::log("worker: INJECTION SUCCESS pid=%u", pid);
            g_target_pid = pid;
            g_injection_complete = true;
            g_dashboard.set_injection_status(InjectionStatus::Active);
        } else {
            DebugLog::log("worker: INJECTION FAILED pid=%u", pid);
            g_dashboard.set_injection_status(InjectionStatus::Error);
            Injector::cleanup_shared_memory(pid);
            Sleep(5000);
        }
    }

    return 0;
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int cmd_show) {
    DebugLog::init();
    DebugLog::log("PerfMonitor v2.1 starting");

    g_perf_monitor.initialize();

    g_dashboard.set_perf_monitor(&g_perf_monitor);
    g_dashboard.set_process_enum(&g_proc_enum);

    if (!g_dashboard.create(instance, cmd_show)) {
        DebugLog::log("dashboard creation failed");
        return 1;
    }

    g_overlay.create(instance);

    RegisterHotKey(g_dashboard.get_hwnd(), 1, 0, VK_F12);

    g_worker_thread = CreateThread(nullptr, 0, injection_worker, nullptr, 0, nullptr);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        if (msg.message == WM_HOTKEY && msg.wParam == 1) {
            g_overlay.toggle();
            if (g_overlay.is_visible()) {
                g_overlay.update_fps(g_perf_monitor.get_fps());
            }
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    g_running = false;

    if (g_injection_complete && g_target_pid != 0) {
        Injector::request_unload(g_target_pid);
        Injector::wait_for_unload(g_target_pid, 5000);
        Injector::cleanup_shared_memory(g_target_pid);
    }

    if (g_worker_thread) {
        WaitForSingleObject(g_worker_thread, 3000);
        CloseHandle(g_worker_thread);
    }

    UnregisterHotKey(g_dashboard.get_hwnd(), 1);
    g_overlay.destroy();
    g_perf_monitor.cleanup();
    DebugLog::cleanup();

    return 0;
}
