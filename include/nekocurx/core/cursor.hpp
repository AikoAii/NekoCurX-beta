#pragma once

#include "nekocurx/core/image.hpp"
#include <chrono>
#include <span>
#include <vector>

namespace nekocurx::core {

// Represents a single frame in a cursor animation
struct CursorFrame {
    Image image;
    Point hotspot;
    std::chrono::milliseconds delay{0}; // 0 for static cursors
};

// Represents a cursor composed of one or more frames (animated)
class Cursor {
public:
    Cursor() = default;

    void add_frame(CursorFrame frame);

    [[nodiscard]] std::span<const CursorFrame> frames() const noexcept { return frames_; }
    [[nodiscard]] std::span<CursorFrame> frames() noexcept { return frames_; }

    [[nodiscard]] bool is_animated() const noexcept { return frames_.size() > 1; }
    [[nodiscard]] bool is_empty() const noexcept { return frames_.empty(); }

private:
    std::vector<CursorFrame> frames_;
};

} // namespace nekocurx::core
