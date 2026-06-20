#include "nekocurx/theme/mapper.hpp"
#include <unordered_map>
#include <string_view>

namespace nekocurx::theme {

MappedTheme Mapper::map_roles(const ThemeInfo& info) {
    MappedTheme mapped;
    mapped.name = info.name;
    mapped.author = info.author;

    // Dictionary mapping Windows INF standard strings to Linux XCursor semantics
    static const std::unordered_map<std::string_view, std::string_view> windows_to_linux = {
        {"pointer", "left_ptr"},
        {"help", "help"},
        {"work", "half_busy"},
        {"busy", "wait"},
        {"cross", "cross"},
        {"text", "xterm"},
        {"hand", "hand2"},
        {"link", "hand2"},
        {"unavailable", "crossed_circle"},
        {"unavailiable", "crossed_circle"}, // Common typo in Windows themes
        {"vert", "sb_v_double_arrow"},
        {"horz", "sb_h_double_arrow"},
        {"dgn1", "fd_double_arrow"},
        {"dgn2", "bd_double_arrow"},
        {"move", "fleur"},
        {"alternate", "up_arrow"}
    };

    for (const auto& [win_role, file] : info.role_to_file) {
        auto it = windows_to_linux.find(win_role);
        if (it != windows_to_linux.end()) {
            // Map known Windows role to Linux role
            mapped.linux_role_to_file[std::string(it->second)] = file;
        }
        // Unknown roles are silently dropped
    }

    return mapped;
}

} // namespace nekocurx::theme
