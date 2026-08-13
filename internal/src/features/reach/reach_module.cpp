#include "reach_module.hpp"
#include "reach_finder.hpp"
#include "../../core/config.hpp"
#include "../../core/unload_handler.hpp"
#include "../../jvm/field_accessor.hpp"
#include "../../jvm/class_resolver.hpp"

float ReachModule::original_reach = 3.0f;
bool  ReachModule::patched = false;

void ReachModule::on_tick() {
    if (UnloadHandler::is_unloading()) return;
    if (!ClassResolver::ready) return;

    if (!Config::settings.reach_enabled) {
        if (patched) restore();
        return;
    }

    if (!ReachFinder::initialized) {
        ReachFinder::find_reach_value();
    }

    if (!patched) {
        original_reach = ReachFinder::get_current_reach();
        patched = true;
    }
}

void ReachModule::restore() {
    patched = false;
}
