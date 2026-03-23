#include "ascii_mapper.hpp"

#include <cstdio>

AsciiMapper::AsciiMapper() {
    charset = " .:-=+*#%@";
}

char AsciiMapper::map_brightness(uint8_t r, uint8_t g, uint8_t b) const {
    uint8_t brightness = (uint8_t)(0.299 * r + 0.587 * g + 0.114 * b);
    int index = brightness * (charset.size() - 1) / 255;
    return charset[index];
}

std::string AsciiMapper::map_color(uint8_t r, uint8_t g, uint8_t b,
                                   char c) const {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "\033[38;2;%d;%d;%dm%c\033[0m", r, g, b, c);
    return std::string(buf);
}

std::string AsciiMapper::map_frame(const Frame &frame) const {
    std::string output;
    output.reserve(frame.width * frame.height * 20);

    for (int row = 0; row < frame.height; row++) {
        for (int col = 0; col < frame.width; col++) {
            const Pixel &p = frame.at(row, col);
            char c = map_brightness(p.r, p.g, p.b);
            output += map_color(p.r, p.g, p.b, c);
        }
        output += '\n';
    }
    return output;
}