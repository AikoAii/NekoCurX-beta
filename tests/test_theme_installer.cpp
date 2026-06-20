#include "nekocurx/theme/installer.hpp"
#include "nekocurx/io/file.hpp"
#include <cassert>
#include <iostream>
#include <filesystem>
#include <cstdlib>

using namespace nekocurx::theme;
namespace fs = std::filesystem;

void test_installer() {
    fs::path temp_home = fs::temp_directory_path() / "nkx_test_home";
    fs::create_directories(temp_home);

    // Mock HOME env
    setenv("HOME", temp_home.string().c_str(), 1);
    unsetenv("XDG_DATA_HOME"); // Ensure it uses HOME fallback

    fs::path mock_theme = fs::temp_directory_path() / "Mock_Theme";
    fs::create_directories(mock_theme / "cursors");
    
    // Create required files to pass validation
    std::vector<std::byte> dummy_byte1 = {std::byte{0}};
    std::vector<std::byte> dummy_byte2 = {std::byte{1}};
    nekocurx::io::write_file((mock_theme / "index.theme").string(), dummy_byte1);
    nekocurx::io::write_file((mock_theme / "cursors" / "left_ptr").string(), dummy_byte2);

    auto result = ThemeInstaller::install(mock_theme.string());

    assert(result.success);
    
    fs::path target_installed = temp_home / ".local" / "share" / "icons" / "Mock_Theme";
    assert(result.installed_path == target_installed.string());

    assert(fs::exists(target_installed / "index.theme"));
    assert(fs::exists(target_installed / "cursors" / "left_ptr"));

    // Cleanup
    fs::remove_all(temp_home);
    fs::remove_all(mock_theme);
}

int main() {
    std::cout << "Running Theme Installer tests...\n";
    test_installer();
    std::cout << "All theme installer tests passed!\n";
    return 0;
}
