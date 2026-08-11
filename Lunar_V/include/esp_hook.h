// ============================================================
// esp_hook.h — glfwSwapBuffers hook + matrix math + 2D draw
// ============================================================
#pragma once
#include <jni.h>

namespace esp {

bool init(JavaVM* vm);
void shutdown();

struct Viewport { int x, y, w, h; };
struct Mat4     { float m[16]; };

const Viewport& current_viewport();
const Mat4&     current_view();
const Mat4&     current_proj();

bool world_to_screen(double wx, double wy, double wz, float& sx, float& sy);
void draw_box_2d(float x0, float y0, float x1, float y1);

// Called from the swap-buffers detour once per frame.
void run_entity_loop(JNIEnv* env);

} // namespace esp
