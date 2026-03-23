#pragma once
#include <chrono>

struct Timer {
    std::chrono::time_point<std::chrono::steady_clock> start;
    int target_fps;

    Timer(int fps = 30);
    void tick();
    double elapsed_ms() const;
};