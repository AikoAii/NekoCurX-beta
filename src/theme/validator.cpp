#include "nekocurx/theme/validator.hpp"
#include "nekocurx/io/file.hpp"
#include <filesystem>
#include <iostream>

namespace nekocurx::theme {
namespace fs = std::filesystem;

ValidateResult ThemeValidator::validate(const std::string& theme_dir) {
    fs::path target(theme_dir);

    if (!fs::exists(target) || !fs::is_directory(target)) {
        return {false, "Directory does not exist or is not a directory: " + theme_dir, 0};
    }

    if (!fs::exists(target / "index.theme")) {
        return {false, "Missing index.theme file.", 0};
    }

    fs::path cursors_dir = target / "cursors";
    if (!fs::exists(cursors_dir) || !fs::is_directory(cursors_dir)) {
        return {false, "Missing cursors/ subdirectory.", 0};
    }

    int valid_cursors = 0;
    int corrupted_cursors = 0;

    for (const auto& entry : fs::directory_iterator(cursors_dir)) {
        if (!entry.is_regular_file()) {
            continue; // Skip symlinks or subdirectories for basic validation
        }

        auto buffer = io::read_file(entry.path().string());
        if (!buffer) {
            corrupted_cursors++;
            continue;
        }

        if (buffer->size() < 4) {
            corrupted_cursors++;
            continue;
        }

        // XCursor magic bytes: "Xcur"
        if ((*buffer)[0] == std::byte{'X'} &&
            (*buffer)[1] == std::byte{'c'} &&
            (*buffer)[2] == std::byte{'u'} &&
            (*buffer)[3] == std::byte{'r'}) {
            valid_cursors++;
        } else {
            corrupted_cursors++;
        }
    }

    if (valid_cursors == 0) {
        return {false, "No valid XCursor files found in cursors/ directory.", 0};
    }

    if (corrupted_cursors > 0) {
        return {true, "Theme is valid, but contains " + std::to_string(corrupted_cursors) + " corrupted/unknown files in cursors/.", valid_cursors};
    }

    return {true, "Theme is valid and conforms to XCursor specifications.", valid_cursors};
}

} // namespace nekocurx::theme
