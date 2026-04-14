#include "matrix_renderer.hpp"

#include <cstdio>
#include <cstdlib>
#include <ctime>

static const int MAX_TRAIL = 16;
static const int MIN_TRAIL = 6;

MatrixRenderer::MatrixRenderer(const std::string &video_path)
    : camera(video_path.empty() ? Camera(0) : Camera(video_path)),
      frame(80, 24),
      timer(Config::DEFAULT_FPS),
      running(false) {
    std::srand((unsigned)std::time(nullptr));
}

bool MatrixRenderer::init() {
    terminal.update_size();
    frame.resize(terminal.width - 1, terminal.height - 1);

    drops.assign(frame.width, {0, 0, false, 1});
    trail_age.assign(frame.height, std::vector<int>(frame.width, -1));
    trail_char.assign(frame.height, std::vector<char>(frame.width, ' '));

    if (!camera.open()) {
        std::fprintf(stderr, "Error: could not open camera\n");
        return false;
    }
    return true;
}

void MatrixRenderer::run() {
    running = true;
    terminal.clear();

    while (running) {
        terminal.update_size();
        int new_w = terminal.width - 1;
        int new_h = terminal.height - 1;
        if (new_w != frame.width || new_h != frame.height) {
            frame.resize(new_w, new_h);
            drops.assign(frame.width, {0, 0, false, 1});
            trail_age.assign(frame.height, std::vector<int>(frame.width, -1));
            trail_char.assign(frame.height,
                              std::vector<char>(frame.width, ' '));
        }

        camera.capture(frame);
        update_drops();
        render_frame();
        timer.tick();
    }
}

void MatrixRenderer::stop() {
    running = false;
    camera.close();
    terminal.clear();
}

void MatrixRenderer::update_drops() {
    static const char *cs = Config::CHARSET;
    static const int cs_len = sizeof(Config::CHARSET) - 1;

    // flicker existing trail characters every frame for vibrancy
    for (int row = 0; row < frame.height; row++) {
        for (int col = 0; col < frame.width; col++) {
            if (trail_age[row][col] >= 0 && (std::rand() % 2) == 0) {
                trail_char[row][col] = cs[std::rand() % cs_len];
            }
        }
    }

    for (int col = 0; col < frame.width; col++) {
        Drop &d = drops[col];

        if (!d.active) {
            // always spawn immediately with small random delay via head offset
            d.active = true;
            d.head = -(std::rand() % (frame.height / 2));
            d.tail = MIN_TRAIL + std::rand() % (MAX_TRAIL - MIN_TRAIL);
            d.speed = 1 + (std::rand() % 2);
            continue;
        }

        for (int s = 0; s < d.speed; s++) {
            if (d.head >= 0 && d.head < frame.height) {
                trail_age[d.head][col] = 0;
                trail_char[d.head][col] = cs[std::rand() % cs_len];
            }
            d.head++;
        }

        for (int row = 0; row < frame.height; row++) {
            if (trail_age[row][col] >= 0) { trail_age[row][col]++; }
        }

        if (d.head >= frame.height + d.tail) {
            d.active = false;
            for (int row = 0; row < frame.height; row++) {
                trail_age[row][col] = -1;
                trail_char[row][col] = ' ';
            }
        }
    }
}

std::string MatrixRenderer::cell_to_ansi(int row, int col, int age) const {
    char buf[64];

    // always sample camera brightness
    const Pixel &p = frame.at(row, col);
    uint8_t brightness = (uint8_t)(0.299 * p.r + 0.587 * p.g + 0.114 * p.b);

    // hard quadratic curve — face features pop, dark areas stay very dim
    float t = brightness / 255.0f;
    int face_green = (int)(30 + 80 * t * t);  // range 30-110, always dim base

    if (age < 0) {
        // no rain — render camera as very dim green base
        int index = brightness * (sizeof(Config::CHARSET) - 2) / 255;
        char ch = Config::CHARSET[index];
        std::snprintf(buf, sizeof(buf), "\033[38;2;0;%d;0m%c\033[0m",
                      face_green, ch);
        return std::string(buf);
    }

    char ch = trail_char[row][col];

    // rain blazes bright — camera brightness boosts it further
    int rain_boost = (int)(150 + 105 * t);  // range 150-255

    if (age == 0) {
        // head — blazing white green
        std::snprintf(buf, sizeof(buf), "\033[38;2;180;255;180m%c\033[0m", ch);
    } else if (age <= 2) {
        // just behind head — full bright boosted by face
        std::snprintf(buf, sizeof(buf), "\033[38;2;0;%d;0m%c\033[0m",
                      rain_boost, ch);
    } else if (age <= 5) {
        int g = rain_boost * 80 / 100;
        std::snprintf(buf, sizeof(buf), "\033[38;2;0;%d;0m%c\033[0m", g, ch);
    } else if (age <= 9) {
        int g = rain_boost * 55 / 100;
        std::snprintf(buf, sizeof(buf), "\033[38;2;0;%d;0m%c\033[0m", g, ch);
    } else if (age <= 13) {
        int g = rain_boost * 30 / 100;
        std::snprintf(buf, sizeof(buf), "\033[38;2;0;%d;0m%c\033[0m", g, ch);
    } else {
        // fading back to dim base
        std::snprintf(buf, sizeof(buf), "\033[38;2;0;%d;0m%c\033[0m",
                      face_green, ch);
    }

    return std::string(buf);
}

void MatrixRenderer::render_frame() {
    std::string output;
    output.reserve(frame.width * frame.height * 24);

    for (int row = 0; row < frame.height; row++) {
        for (int col = 0; col < frame.width; col++) {
            output += cell_to_ansi(row, col, trail_age[row][col]);
        }
        output += '\n';
    }

    terminal.move_cursor_home();
    terminal.print(output.c_str());
}