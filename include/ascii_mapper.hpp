#pragma once
#include <string>

#include "frame.hpp"

struct AsciiChar {
    char ch;
    uint8_t r, g, b;
};

struct AsciiMapper {
    std::string charset;

    AsciiMapper();
    void load_charset(const std::string &path);
    AsciiChar map(const Pixel &pixel, bool is_edge) const;

   private:
    float luminance(const Pixel &pixel) const;
};