#pragma once

#include "nekocurx/core/cursor.hpp"
#include <string>
#include <string_view>
#include <vector>
#include <cstddef>
#include <span>
#include <optional>

namespace nekocurx::converter {

enum class Format {
    Unknown,
    XCursor,
    CUR,
    ANI
};

struct ConvertResult {
    bool success{false};
    std::string error_message;
    std::vector<std::byte> output_data;
};

class ConverterService {
public:
    [[nodiscard]] static Format detect_format(std::span<const std::byte> data);
    [[nodiscard]] static ConvertResult convert(std::span<const std::byte> input_data, Format target_format);
};

} // namespace nekocurx::converter
