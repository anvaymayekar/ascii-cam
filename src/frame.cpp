#include "frame.hpp"

Frame::Frame(int w, int h) : width(w), height(h) {
    pixels.assign(h, std::vector<Pixel>(w, {0, 0, 0}));
}

Pixel &Frame::at(int row, int col) { return pixels[row][col]; }

const Pixel &Frame::at(int row, int col) const { return pixels[row][col]; }

void Frame::resize(int w, int h) {
    width = w;
    height = h;
    pixels.assign(h, std::vector<Pixel>(w, {0, 0, 0}));
}