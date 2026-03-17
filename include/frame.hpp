#pragma once
#include <cstdint>
#include <vector>

struct Pixel {
    uint8_t r, g, b;
};

struct Frame {
    std::vector<std::vector<Pixel>> pixels;
    int width;
    int height;

    Frame(int w, int h);
    Pixel &at(int row, int col);
    const Pixel &at(int row, int col) const;
    void resize(int w, int h);
};