#include "nekocurx/theme/builder.hpp"
#include "nekocurx/theme/inf_parser.hpp"
#include "nekocurx/theme/mapper.hpp"
#include "nekocurx/io/file.hpp"
#include "nekocurx/parser/ani.hpp"
#include "nekocurx/parser/cur.hpp"
#include "nekocurx/writer/xcursor.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>

namespace nekocurx::theme {

BuildResult ThemeBuilder::build(const std::string& input_dir, const std::string& output_dir) {
    namespace fs = std::filesystem;

    fs::path in_path(input_dir);
    fs::path inf_file = in_path / "install.inf";

    if (!fs::exists(inf_file)) {
        return {false, "Missing install.inf in directory: " + input_dir, 0};
    }

    auto buffer = io::read_file(inf_file.string());
    if (!buffer) {
        return {false, "Failed to read install.inf", 0};
    }

    std::string_view content(reinterpret_cast<const char*>(buffer->data()), buffer->size());
    auto theme_info = INFParser::parse(content);
    if (!theme_info) {
        return {false, "Failed to parse [Strings] from install.inf", 0};
    }

    auto mapped = Mapper::map_roles(*theme_info);

    // Default name if not provided
    std::string theme_name = mapped.name.empty() ? "NekoCurX_Theme" : mapped.name;

    fs::path out_path = fs::path(output_dir) / theme_name;
    fs::path out_cursors = out_path / "cursors";

    try {
        fs::create_directories(out_cursors);
    } catch (const fs::filesystem_error& e) {
        return {false, "Failed to create output directories: " + std::string(e.what()), 0};
    }

    // Write index.theme
    fs::path index_file = out_path / "index.theme";
    std::ofstream out_index(index_file);
    if (out_index) {
        out_index << "[Icon Theme]\n";
        out_index << "Name=" << theme_name << "\n";
        out_index << "Comment=Converted by NekoCurX\n";
    }

    int files_converted = 0;

    for (const auto& [linux_role, win_file] : mapped.linux_role_to_file) {
        fs::path win_path = in_path / win_file;
        if (!fs::exists(win_path)) {
            std::cerr << "Warning: Cursor file not found: " << win_file << "\n";
            continue;
        }

        auto asset_buffer = io::read_file(win_path.string());
        if (!asset_buffer) {
            std::cerr << "Warning: Failed to read file: " << win_file << "\n";
            continue;
        }

        // Determine type based on extension or magic bytes (simplified logic here, rely on extension for now)
        auto ext = win_path.extension().string();
        for (char& c : ext) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

        parser::ParseResult<core::Cursor> parse_res = parser::ParseResult<core::Cursor>::fail("Unknown type");

        if (ext == ".ani") {
            parse_res = parser::ANIParser::parse(*asset_buffer);
        } else if (ext == ".cur") {
            parse_res = parser::CURParser::parse(*asset_buffer);
        } else {
            std::cerr << "Warning: Unsupported file extension for " << win_file << "\n";
            continue;
        }

        if (!parse_res.success) {
            std::cerr << "Warning: Failed to parse " << win_file << ": " << parse_res.error_message << "\n";
            continue;
        }

        fs::path linux_path = out_cursors / linux_role;
        std::vector<std::byte> encoded_bytes;
        auto write_res = writer::XCursorWriter::write(parse_res.value, encoded_bytes);
        if (!write_res.success) {
            std::cerr << "Warning: Failed to encode " << win_file << ": " << write_res.error_message << "\n";
            continue;
        }
        
        if (io::write_file(linux_path.string(), encoded_bytes)) {
            files_converted++;
        } else {
            std::cerr << "Warning: Failed to write XCursor file: " << linux_role << "\n";
        }
    }

    return {true, "Successfully built theme '" + theme_name + "'", files_converted};
}

} // namespace nekocurx::theme
