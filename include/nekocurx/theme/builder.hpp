#pragma once
#include <string>

namespace nekocurx::theme {

struct BuildResult {
    bool success;
    std::string message;
    int files_converted{0};
};

class ThemeBuilder {
public:
    static BuildResult build(const std::string& input_dir, const std::string& output_dir);
};

} // namespace nekocurx::theme
