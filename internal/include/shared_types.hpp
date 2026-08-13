#pragma once

#ifdef CHRONOS_INTERNAL
#include "pic_runtime.hpp"
#else
#include <cstdint>
#endif

struct SharedState {
    volatile uint32_t magic;
    volatile bool     injection_complete;
    volatile bool     unload_requested;
    volatile bool     unload_complete;
    volatile bool     esp_enabled;
    volatile bool     reach_enabled;
    volatile bool     triggerbot_enabled;
    volatile float    reach_distance;
    volatile int32_t  triggerbot_cps;
    volatile int32_t  triggerbot_delay_ms;
    volatile bool     streamproof_mode;
    volatile uint32_t entity_count;
    volatile uint32_t launcher_pid;
    volatile uint32_t target_pid;
    volatile uint32_t debug_stage;

    // --- Debug instrumentation (launcher reads these) ---
    volatile uint32_t debug_module_version;   // canary: 0xC4520007 = new build with full debug
    volatile uint32_t debug_hook_counter;     // frames where hook fired with GL context
    volatile uint32_t debug_hook_flags;       // diagnostic bit flags (see below)
    volatile uint32_t debug_swap_addr_lo;     // low 32 bits of hooked SwapBuffers address
    volatile uint32_t debug_swap_addr_hi;     // high 32 bits of hooked SwapBuffers address
    volatile int32_t  debug_gl_profile;       // GL_CONTEXT_PROFILE_MASK result (1=core, 2=compat)
    volatile int32_t  debug_viewport_w;       // viewport width on last frame
    volatile int32_t  debug_viewport_h;       // viewport height on last frame
    volatile uint32_t debug_install_result;   // OpenGLHook::install return: 0=fail, 1=ok, 2=install_inline null, 3=addr null
    volatile uint32_t debug_patch_byte;       // first byte of patched SwapBuffers (should be 0xE9 or 0xFF)
    volatile uint32_t debug_relay_used;       // 1 if 5-byte relay, 2 if 14-byte direct, 0 if neither
    // debug_hook_flags bits:
    //   0x01 = hook function was called (any context)
    //   0x02 = hook called with valid GL context
    //   0x04 = glBegin is non-null (legacy GL available)
    //   0x08 = GetAsyncKeyState is non-null
    //   0x10 = viewport width > 0
    //   0x20 = menu is currently visible
    //   0x40 = glPushAttrib is non-null
    //   0x80 = glOrtho is non-null

    uint8_t           reserved[148];
};

static_assert(sizeof(SharedState) <= 256, "SharedState exceeds expected size");
