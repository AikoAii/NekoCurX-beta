#pragma once

#include <cstdint>
#include <cstddef>
#include <span>
#include <optional>
#include <bit>
#include <cstring>

namespace nekocurx::io {

namespace detail {
    template<typename T>
    constexpr T byteswap(T value) noexcept {
        if constexpr (sizeof(T) == 1) {
            return value;
        } else if constexpr (sizeof(T) == 2) {
            return static_cast<T>((value >> 8) | (value << 8));
        } else if constexpr (sizeof(T) == 4) {
            return static_cast<T>((value >> 24) |
                                  ((value & 0x00FF0000) >> 8) |
                                  ((value & 0x0000FF00) << 8) |
                                  (value << 24));
        } else if constexpr (sizeof(T) == 8) {
            return static_cast<T>((value >> 56) |
                                  ((value & 0x00FF000000000000) >> 40) |
                                  ((value & 0x0000FF0000000000) >> 24) |
                                  ((value & 0x000000FF00000000) >> 8) |
                                  ((value & 0x00000000FF000000) << 8) |
                                  ((value & 0x0000000000FF0000) << 24) |
                                  ((value & 0x000000000000FF00) << 40) |
                                  (value << 56));
        }
        return value;
    }
}

class BufferReader {
public:
    explicit BufferReader(std::span<const std::byte> buffer) noexcept : buffer_(buffer) {}

    [[nodiscard]] size_t offset() const noexcept { return offset_; }
    [[nodiscard]] size_t remaining() const noexcept { return buffer_.size() - offset_; }
    [[nodiscard]] bool is_eof() const noexcept { return offset_ >= buffer_.size(); }

    void skip(size_t bytes) noexcept {
        if (bytes > remaining()) {
            offset_ = buffer_.size();
        } else {
            offset_ += bytes;
        }
    }
    
    bool seek(size_t offset) noexcept {
        if (offset > buffer_.size()) return false;
        offset_ = offset;
        return true;
    }

    template <typename T>
    [[nodiscard]] std::optional<T> read_le() noexcept {
        if (remaining() < sizeof(T)) return std::nullopt;
        T value;
        std::memcpy(&value, buffer_.data() + offset_, sizeof(T));
        offset_ += sizeof(T);
        if constexpr (std::endian::native == std::endian::big) {
            value = detail::byteswap(value);
        }
        return value;
    }

    template <typename T>
    [[nodiscard]] std::optional<T> read_be() noexcept {
        if (remaining() < sizeof(T)) return std::nullopt;
        T value;
        std::memcpy(&value, buffer_.data() + offset_, sizeof(T));
        offset_ += sizeof(T);
        if constexpr (std::endian::native == std::endian::little) {
            value = detail::byteswap(value);
        }
        return value;
    }

    [[nodiscard]] std::optional<std::span<const std::byte>> read_bytes(size_t length) noexcept {
        if (remaining() < length) return std::nullopt;
        auto result = buffer_.subspan(offset_, length);
        offset_ += length;
        return result;
    }

private:
    std::span<const std::byte> buffer_;
    size_t offset_{0};
};

} // namespace nekocurx::io
