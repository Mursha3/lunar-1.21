// ============================================================
// gui.hpp — Dear ImGui overlay + WndProc hook (payload side)
// ============================================================
#pragma once

namespace gui {

// Called from esp::init() on the payload init thread — installs the
// WndProc detour only. ImGui / OpenGL3 backend init is deferred to the
// first render() call because it requires a current GL context (which
// only exists on the render thread inside the swap-buffers hook).
bool init();

// Called from esp::hkSwapBuffers each frame, after the ESP render pass.
// First call also initializes ImGui + Win32 + OpenGL3 backends.
void render();

// Called from esp::shutdown() AFTER the swap-buffers detour has drained
// but BEFORE MinHook is disabled — restores the original WndProc and
// tears down ImGui state.
void shutdown();

// Menu-gated state consumed by the ESP dispatcher.
bool is_esp_enabled();
bool is_menu_visible();

} // namespace gui
