#pragma once
#include <string>
#include <optional>

namespace nekocurx::theme {

struct InstallResult {
    bool success;
    std::string message;
    std::string installed_path;
};

class ThemeInstaller {
public:
    static InstallResult install(const std::string& theme_dir);
private:
    static std::optional<std::string> get_target_directory();
};

} // namespace nekocurx::theme
