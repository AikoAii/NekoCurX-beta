#include "nekocurx/core/image.hpp"
#include <stdexcept>

namespace nekocurx::core {

Image::Image(uint32_t width, uint32_t height)
    : dims_{width, height}, pixels_(width * height) {
}

Pixel& Image::pixel_at(uint32_t x, uint32_t y) {
    if (x >= dims_.width || y >= dims_.height) {
        throw std::out_of_range("Pixel coordinates out of bounds");
    }
    return pixels_[y * dims_.width + x];
}

const Pixel& Image::pixel_at(uint32_t x, uint32_t y) const {
    if (x >= dims_.width || y >= dims_.height) {
        throw std::out_of_range("Pixel coordinates out of bounds");
    }
    return pixels_[y * dims_.width + x];
}

} // namespace nekocurx::core
