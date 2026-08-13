#pragma once
#include "../../jvm/field_accessor.hpp"

class ReachFinder {
public:
    static bool  initialized;
    static jclass game_mode_class;
    static jfieldID reach_field;
    static jmethodID get_reach_method;

    static bool find_reach_value();
    static void set_reach(float value);
    static float get_current_reach();
    static void cleanup();
};
