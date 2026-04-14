#include "renderer.hpp"

#include <cstdio>

Renderer::Renderer(const std::string &video_path)
    : camera(video_path.empty() ? Camera(0) : Camera(video_path)),
      frame(80, 24),
      timer(Config::DEFAULT_FPS),
      running(false) {
}

bool Renderer::init() {
    terminal.update_size();
    frame.resize(terminal.width, terminal.height);

    if (!camera.open()) {
        std::fprintf(stderr, "Error: could not open camera\n");
        return false;
    }
    return true;
}

void Renderer::run() {
    running = true;
    terminal.clear();

    while (running) {
        terminal.update_size();
        frame.resize(terminal.width, terminal.height);
        render_frame();
        timer.tick();
    }
}

void Renderer::stop() {
    running = false;
    camera.close();
    terminal.clear();
}

void Renderer::render_frame() {
    if (!camera.capture(frame)) return;
    std::string output = mapper.map_frame(frame);
    terminal.move_cursor_home();
    terminal.print(output.c_str());
}