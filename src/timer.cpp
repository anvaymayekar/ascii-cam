#include "timer.hpp"

#include <chrono>
#include <thread>

Timer::Timer(int fps) : target_fps(fps) {
    start = std::chrono::steady_clock::now();
}

double Timer::elapsed_ms() const {
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(now - start).count();
}

void Timer::tick() {
    double frame_time = 1000.0 / target_fps;
    double elapsed = elapsed_ms();
    if (elapsed < frame_time) {
        std::this_thread::sleep_for(
            std::chrono::duration<double, std::milli>(frame_time - elapsed));
    }
    start = std::chrono::steady_clock::now();
}