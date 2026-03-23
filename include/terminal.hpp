#pragma once
#include <cstdint>

struct Terminal {
    int width;
    int height;

    Terminal();
    void update_size();
    void clear();
    void move_cursor_home();
    void print(const char *str);
};