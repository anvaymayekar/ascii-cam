#pragma once
#include <string>
#include <vector>

#include "camera.hpp"
#include "config.hpp"
#include "frame.hpp"
#include "terminal.hpp"
#include "timer.hpp"

struct Drop {
    int head;
    int tail;
    bool active;
    int speed;
};

struct MatrixRenderer {
    Camera camera;
    Frame frame;
    Terminal terminal;
    Timer timer;
    bool running;

    std::vector<Drop> drops;
    std::vector<std::vector<int>> trail_age;
    std::vector<std::vector<char>> trail_char;

    MatrixRenderer(const std::string &video_path = "");
    bool init();
    void run();
    void stop();

   private:
    void update_drops();
    void render_frame();
    std::string cell_to_ansi(int row, int col, int age) const;
};