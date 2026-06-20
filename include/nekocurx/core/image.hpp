#pragma once

#include "nekocurx/core/types.hpp"
#include <span>
#include <vector>

namespace nekocurx::core {

class Image {
public:
    Image() = default;
    Image(uint32_t width, uint32_t height);

    // RAII / Value semantics
    Image(const Image&) = default;
    Image& operator=(const Image&) = default;
    Image(Image&&) noexcept = default;
    Image& operator=(Image&&) noexcept = default;

    [[nodiscard]] Dimensions dimensions() const noexcept { return dims_; }
    [[nodiscard]] uint32_t width() const noexcept { return dims_.width; }
    [[nodiscard]] uint32_t height() const noexcept { return dims_.height; }
    [[nodiscard]] bool is_empty() const noexcept { return dims_.is_empty(); }

    // Direct access to pixel data
    [[nodiscard]] std::span<Pixel> pixels() noexcept { return pixels_; }
    [[nodiscard]] std::span<const Pixel> pixels() const noexcept { return pixels_; }

    Pixel& pixel_at(uint32_t x, uint32_t y);
    [[nodiscard]] const Pixel& pixel_at(uint32_t x, uint32_t y) const;

private:
    Dimensions dims_;
    std::vector<Pixel> pixels_;
};

} // namespace nekocurx::core
