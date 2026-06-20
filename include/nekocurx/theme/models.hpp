#pragma once
#include <string>
#include <map>

namespace nekocurx::theme {

struct ThemeInfo {
    std::string name;
    std::string author;
    std::map<std::string, std::string> role_to_file; // e.g., "pointer" -> "arrow.cur"
};

} // namespace nekocurx::theme
