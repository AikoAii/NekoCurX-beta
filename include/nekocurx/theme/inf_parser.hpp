#pragma once

#include "nekocurx/theme/models.hpp"
#include <string_view>
#include <optional>

namespace nekocurx::theme {

class INFParser {
public:
    // Parses a Windows install.inf file content
    [[nodiscard]] static std::optional<ThemeInfo> parse(std::string_view content);
};

} // namespace nekocurx::theme
