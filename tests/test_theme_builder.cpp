#include "nekocurx/theme/builder.hpp"
#include "nekocurx/io/file.hpp"
#include <cassert>
#include <iostream>
#include <filesystem>

using namespace nekocurx::theme;
namespace fs = std::filesystem;

void build_mock_cur(const std::string& path) {
    std::vector<std::byte> mock;
    auto add_16 = [&mock](uint16_t v) {
        mock.push_back(static_cast<std::byte>(v & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 8) & 0xFF));
    };
    auto add_32 = [&mock](uint32_t v) {
        mock.push_back(static_cast<std::byte>(v & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 8) & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 16) & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 24) & 0xFF));
    };
    
    add_16(0); add_16(2); add_16(1);
    mock.push_back(std::byte{1}); mock.push_back(std::byte{1}); mock.push_back(std::byte{0}); mock.push_back(std::byte{0});
    add_16(0); add_16(0); add_32(40 + 4 + 4); add_32(22);
    
    add_32(40); add_32(1); add_32(2); add_16(1); add_16(32); add_32(0); add_32(0); add_32(0); add_32(0); add_32(0); add_32(0);
    mock.push_back(std::byte{0x00}); mock.push_back(std::byte{0x00}); mock.push_back(std::byte{0xFF}); mock.push_back(std::byte{0xFF});
    add_32(0);
    
    nekocurx::io::write_file(path, mock);
}

void test_builder() {
    fs::path temp_dir = fs::temp_directory_path() / "nkx_test_theme";
    fs::create_directories(temp_dir);

    // Write mock inf
    std::string inf_content = "[Strings]\nSCHEME_NAME=\"Mock Theme\"\npointer=\"arrow.cur\"\n";
    nekocurx::io::write_file((temp_dir / "install.inf").string(), {reinterpret_cast<const std::byte*>(inf_content.data()), inf_content.size()});

    // Write mock cur
    build_mock_cur((temp_dir / "arrow.cur").string());

    // Build theme
    fs::path out_dir = fs::temp_directory_path() / "nkx_test_out";
    fs::remove_all(out_dir);

    auto result = ThemeBuilder::build(temp_dir.string(), out_dir.string());
    
    assert(result.success);
    assert(result.files_converted == 1);

    // Verify output structure
    assert(fs::exists(out_dir / "Mock Theme" / "index.theme"));
    assert(fs::exists(out_dir / "Mock Theme" / "cursors" / "left_ptr"));

    // Cleanup
    fs::remove_all(temp_dir);
    fs::remove_all(out_dir);
}

int main() {
    std::cout << "Running Theme Builder tests...\n";
    test_builder();
    std::cout << "All theme builder tests passed!\n";
    return 0;
}
