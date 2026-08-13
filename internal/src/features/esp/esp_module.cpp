#include "esp_module.hpp"
#include "entity_scanner.hpp"
#include "world_to_screen.hpp"
#include "esp_renderer.hpp"
#include "../../core/config.hpp"
#include "../../core/unload_handler.hpp"
#include "../../stealth/streamproof.hpp"

void ESPModule::render(HDC hdc) {
    if (!Config::settings.esp_enabled) return;
    if (UnloadHandler::is_unloading()) return;
    if (StreamProof::should_hide()) return;

    auto& gl = ApiResolver::api;

    float view_matrix[16];
    float proj_matrix[16];
    int viewport[4];

    gl.gl_get_floatv(GL_MODELVIEW_MATRIX, view_matrix);
    gl.gl_get_floatv(GL_PROJECTION_MATRIX, proj_matrix);
    gl.gl_get_integerv(GL_VIEWPORT, viewport);

    if (viewport[2] <= 0 || viewport[3] <= 0) return;

    ESPRenderer::initialize();
    ESPRenderer::setup_ortho(viewport[2], viewport[3]);

    for (int i = 0; i < EntityScanner::entity_count; ++i) {
        EntityData& entity = EntityScanner::entities[i];

        if (entity.distance > Config::settings.esp_max_distance) continue;
        if (entity.is_teammate && !Config::settings.esp_box) continue;

        Vec2 screen_min, screen_max;
        bool visible = WorldToScreen::project_bb(
            entity.bounding_box, view_matrix, proj_matrix, viewport,
            &screen_min, &screen_max
        );

        if (!visible) {
            Vec2 screen_pos;
            visible = WorldToScreen::project(
                entity.position, view_matrix, proj_matrix, viewport, &screen_pos
            );
            if (visible) {
                screen_min = { screen_pos.x - 10.0f, screen_pos.y - 20.0f };
                screen_max = { screen_pos.x + 10.0f, screen_pos.y + 5.0f };
            }
        }

        if (!visible) continue;

        ESPRenderer::draw_entity(entity, screen_min, screen_max);
    }

    ESPRenderer::restore_state();
}
