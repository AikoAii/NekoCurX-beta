#pragma once

#include <cstdint>

namespace nekocurx::core {

// RGBA pixel representation
struct Pixel {
    uint8_t r{0};
    uint8_t g{0};
    uint8_t b{0};
    uint8_t a{0};

    // Simple default constructor
    constexpr Pixel() noexcept = default;
    constexpr Pixel(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255) noexcept
        : r(red), g(green), b(blue), a(alpha) {}
};

// Represents 2D dimensions
struct Dimensions {
    uint32_t width{0};
    uint32_t height{0};

    constexpr bool is_empty() const noexcept { return width == 0 || height == 0; }
    constexpr bool operator==(const Dimensions&) const noexcept = default;
};

// Represents a 2D point (e.g., hotspot)
struct Point {
    uint32_t x{0};
    uint32_t y{0};

    constexpr bool operator==(const Point&) const noexcept = default;
};

} // namespace nekocurx::core
