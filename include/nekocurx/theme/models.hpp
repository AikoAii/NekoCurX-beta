#pragma once
#include <string>
#include <map>

namespace nekocurx::theme {

struct ThemeInfo {
    std::string name;
    std::string author;
    std::map<std::string, std::string> role_to_file; // e.g., "pointer" -> "arrow.cur"
};

struct MappedTheme {
    std::string name;
    std::string author;
    std::map<std::string, std::string> linux_role_to_file; // e.g., "left_ptr" -> "arrow.cur"
};

} // namespace nekocurx::theme
