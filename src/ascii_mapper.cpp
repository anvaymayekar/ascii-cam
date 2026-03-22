#include "ascii_mapper.hpp"

#include <fstream>
#include <stdexcept>

static const std::string DEFAULT_CHARSET =
    " .'`^\",:;Il!i><~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";

AsciiMapper::AsciiMapper() {
    charset = DEFAULT_CHARSET;
}

void AsciiMapper::load_charset(const std::string &path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open charset file: " + path);
    }
    std::getline(file, charset);
}

float AsciiMapper::luminance(const Pixel &pixel) const {
    return (0.2126f * pixel.r + 0.7152f * pixel.g + 0.0722f * pixel.b) / 255.0f;
}

AsciiChar AsciiMapper::map(const Pixel &pixel, bool is_edge) const {
    if (is_edge) { return {'@', pixel.r, pixel.g, pixel.b}; }

    float lum = luminance(pixel);
    int index = static_cast<int>(lum * (charset.size() - 1));
    return {charset[index], pixel.r, pixel.g, pixel.b};
}