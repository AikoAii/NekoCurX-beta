#pragma once
#include <string>

namespace nekocurx::theme {

struct ValidateResult {
    bool success;
    std::string message;
    int valid_cursors{0};
};

class ThemeValidator {
public:
    static ValidateResult validate(const std::string& theme_dir);
};

} // namespace nekocurx::theme
