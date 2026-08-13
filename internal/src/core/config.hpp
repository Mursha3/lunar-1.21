#pragma once
#include "api_resolver.hpp"
#include "../../include/shared_types.hpp"

struct Settings {
    bool  esp_enabled;
    bool  esp_box;
    bool  esp_tracer;
    bool  esp_health;
    bool  esp_name;
    bool  esp_distance;
    float esp_color_player[4];
    float esp_color_hostile[4];
    float esp_color_friendly[4];
    float esp_max_distance;
    float esp_line_width;

    bool  reach_enabled;
    float reach_distance;

    bool  triggerbot_enabled;
    int   triggerbot_key;
    int   triggerbot_cps;
    int   triggerbot_delay_min;
    int   triggerbot_delay_max;
    float triggerbot_miss_rate;
    int   triggerbot_cooldown_ms;

    bool  streamproof_mode;
    bool  rainbow_mode;
    float rainbow_speed;
    int   unload_key;
};

class Config {
public:
    static Settings settings;
    static void load();
    static void sync_from_shared(SharedState* shared);
    static void sync_to_shared(SharedState* shared);
};
