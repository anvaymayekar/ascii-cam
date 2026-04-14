#pragma once
#include <string>

#include "ascii_mapper.hpp"
#include "camera.hpp"
#include "config.hpp"
#include "frame.hpp"
#include "terminal.hpp"
#include "timer.hpp"

struct Renderer {
    Camera camera;
    Frame frame;
    AsciiMapper mapper;
    Terminal terminal;
    Timer timer;
    bool running;

    Renderer(const std::string &video_path = "");
    bool init();
    void run();
    void stop();

   private:
    void render_frame();
};