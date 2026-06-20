#include "nekocurx/theme/installer.hpp"
#include <filesystem>
#include <cstdlib>

namespace nekocurx::theme {
namespace fs = std::filesystem;

std::optional<std::string> ThemeInstaller::get_target_directory() {
    const char* xdg_data_home = std::getenv("XDG_DATA_HOME");
    if (xdg_data_home && *xdg_data_home != '\0') {
        return (fs::path(xdg_data_home) / "icons").string();
    }

    const char* home = std::getenv("HOME");
    if (home && *home != '\0') {
        return (fs::path(home) / ".local" / "share" / "icons").string();
    }

    return std::nullopt;
}

InstallResult ThemeInstaller::install(const std::string& theme_dir) {
    fs::path source(theme_dir);

    if (!fs::exists(source) || !fs::is_directory(source)) {
        return {false, "Theme directory does not exist: " + theme_dir, ""};
    }

    if (!fs::exists(source / "index.theme") || !fs::exists(source / "cursors")) {
        return {false, "Directory is not a valid built theme. Missing index.theme or cursors/ sub-directory.", ""};
    }

    auto target_base = get_target_directory();
    if (!target_base) {
        return {false, "Could not determine local icons directory. Is HOME set?", ""};
    }

    fs::path target_dir = fs::path(*target_base) / source.filename();

    try {
        fs::create_directories(*target_base);
        
        // Copy recursively, overwriting existing files
        fs::copy(source, target_dir, fs::copy_options::recursive | fs::copy_options::overwrite_existing);
    } catch (const fs::filesystem_error& e) {
        return {false, "Failed to copy theme: " + std::string(e.what()), ""};
    }

    return {true, "Successfully installed theme '" + source.filename().string() + "'", target_dir.string()};
}

} // namespace nekocurx::theme
