#include "nekocurx/theme/inf_parser.hpp"
#include <sstream>
#include <algorithm>
#include <cctype>

namespace nekocurx::theme {

static inline void trim(std::string &s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) { return !std::isspace(ch); }));
    s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) { return !std::isspace(ch); }).base(), s.end());
}

static inline void strip_quotes(std::string &s) {
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        s = s.substr(1, s.size() - 2);
    }
}

std::optional<ThemeInfo> INFParser::parse(std::string_view content) {
    ThemeInfo info;
    std::istringstream stream{std::string(content)};
    std::string line;
    
    bool in_strings_section = false;

    while (std::getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        auto comment_pos = line.find(';');
        if (comment_pos != std::string::npos) {
            line = line.substr(0, comment_pos);
        }

        trim(line);
        if (line.empty()) continue;

        if (line.front() == '[' && line.back() == ']') {
            std::string section_name = line.substr(1, line.size() - 2);
            std::string section_lower = section_name;
            std::transform(section_lower.begin(), section_lower.end(), section_lower.begin(), [](unsigned char c){ return std::tolower(c); });
            
            if (section_lower == "strings") {
                in_strings_section = true;
            } else {
                in_strings_section = false;
            }
            continue;
        }

        if (in_strings_section) {
            auto eq_pos = line.find('=');
            if (eq_pos != std::string::npos) {
                std::string key = line.substr(0, eq_pos);
                std::string value = line.substr(eq_pos + 1);
                
                trim(key);
                trim(value);
                strip_quotes(key);
                strip_quotes(value);

                std::transform(key.begin(), key.end(), key.begin(), [](unsigned char c){ return std::tolower(c); });

                if (key == "scheme_name") {
                    info.name = value;
                } else if (!key.empty() && !value.empty()) {
                    info.role_to_file[key] = value;
                }
            }
        }
    }

    if (info.role_to_file.empty()) {
        return std::nullopt;
    }

    if (info.name.empty()) {
        info.name = "Imported Theme";
    }

    return info;
}

} // namespace nekocurx::theme
