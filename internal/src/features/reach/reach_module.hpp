#pragma once

class ReachModule {
public:
    static void on_tick();
    static void restore();

private:
    static float  original_reach;
    static bool   patched;
};
