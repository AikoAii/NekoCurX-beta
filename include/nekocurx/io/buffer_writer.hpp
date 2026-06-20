#pragma once

#include "nekocurx/io/buffer_reader.hpp" // For detail::byteswap
#include <cstdint>
#include <cstddef>
#include <span>
#include <vector>
#include <bit>
#include <cstring>

namespace nekocurx::io {

class BufferWriter {
public:
    BufferWriter() = default;

    [[nodiscard]] size_t size() const noexcept { return buffer_.size(); }
    [[nodiscard]] std::span<const std::byte> data() const noexcept { return buffer_; }
    [[nodiscard]] const std::vector<std::byte>& buffer() const noexcept { return buffer_; }

    template <typename T>
    void write_le(T value) {
        if constexpr (std::endian::native == std::endian::big) {
            value = detail::byteswap(value);
        }
        auto* ptr = reinterpret_cast<const std::byte*>(&value);
        buffer_.insert(buffer_.end(), ptr, ptr + sizeof(T));
    }

    template <typename T>
    void write_be(T value) {
        if constexpr (std::endian::native == std::endian::little) {
            value = detail::byteswap(value);
        }
        auto* ptr = reinterpret_cast<const std::byte*>(&value);
        buffer_.insert(buffer_.end(), ptr, ptr + sizeof(T));
    }

    void write_bytes(std::span<const std::byte> bytes) {
        buffer_.insert(buffer_.end(), bytes.begin(), bytes.end());
    }

    void overwrite_le_at(size_t offset, uint32_t value) {
        if (offset + sizeof(uint32_t) > buffer_.size()) return;
        if constexpr (std::endian::native == std::endian::big) {
            value = detail::byteswap(value);
        }
        std::memcpy(buffer_.data() + offset, &value, sizeof(uint32_t));
    }

private:
    std::vector<std::byte> buffer_;
};

} // namespace nekocurx::io
