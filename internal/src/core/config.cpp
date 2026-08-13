#include "config.hpp"

Settings Config::settings = {};

void Config::load() {
    settings.esp_enabled       = true;
    settings.esp_box           = true;
    settings.esp_tracer        = true;
    settings.esp_health        = true;
    settings.esp_name          = false;
    settings.esp_distance      = true;
    settings.esp_color_player[0] = 1.0f; settings.esp_color_player[1] = 0.0f;
    settings.esp_color_player[2] = 0.0f; settings.esp_color_player[3] = 1.0f;
    settings.esp_color_hostile[0] = 1.0f; settings.esp_color_hostile[1] = 0.5f;
    settings.esp_color_hostile[2] = 0.0f; settings.esp_color_hostile[3] = 1.0f;
    settings.esp_color_friendly[0] = 0.0f; settings.esp_color_friendly[1] = 1.0f;
    settings.esp_color_friendly[2] = 0.0f; settings.esp_color_friendly[3] = 1.0f;
    settings.esp_max_distance  = 64.0f;
    settings.esp_line_width    = 1.5f;

    settings.reach_enabled     = true;
    settings.reach_distance    = 3.5f;

    settings.triggerbot_enabled    = false;
    settings.triggerbot_key        = VK_XBUTTON1;
    settings.triggerbot_cps        = 10;
    settings.triggerbot_delay_min  = 50;
    settings.triggerbot_delay_max  = 150;
    settings.triggerbot_miss_rate  = 0.05f;
    settings.triggerbot_cooldown_ms = 300;

    settings.streamproof_mode  = false;
    settings.rainbow_mode      = false;
    settings.rainbow_speed     = 0.5f;
    settings.unload_key        = VK_END;
}

void Config::sync_from_shared(SharedState* shared) {
    if (!shared) return;
    settings.esp_enabled         = shared->esp_enabled;
    settings.reach_enabled       = shared->reach_enabled;
    settings.triggerbot_enabled  = shared->triggerbot_enabled;
    settings.reach_distance      = shared->reach_distance;
    settings.triggerbot_cps      = shared->triggerbot_cps;
    settings.triggerbot_delay_min = shared->triggerbot_delay_ms;
    settings.streamproof_mode    = shared->streamproof_mode;
}

void Config::sync_to_shared(SharedState* shared) {
    if (!shared) return;
    shared->esp_enabled         = settings.esp_enabled;
    shared->reach_enabled       = settings.reach_enabled;
    shared->triggerbot_enabled  = settings.triggerbot_enabled;
    shared->reach_distance      = settings.reach_distance;
    shared->triggerbot_cps      = settings.triggerbot_cps;
    shared->triggerbot_delay_ms = settings.triggerbot_delay_min;
    shared->streamproof_mode    = settings.streamproof_mode;
}
