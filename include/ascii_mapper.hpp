#pragma once
#include <string>
#include <vector>

#include "frame.hpp"

struct AsciiMapper {
    std::string charset;

    AsciiMapper();
    char map_brightness(uint8_t r, uint8_t g, uint8_t b) const;
    std::string map_color(uint8_t r, uint8_t g, uint8_t b, char c) const;
    std::string map_frame(const Frame &frame) const;
};