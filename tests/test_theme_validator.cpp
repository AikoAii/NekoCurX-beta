#include "nekocurx/theme/validator.hpp"
#include "nekocurx/io/file.hpp"
#include <cassert>
#include <iostream>
#include <filesystem>

using namespace nekocurx::theme;
namespace fs = std::filesystem;

void test_validator() {
    fs::path temp_dir = fs::temp_directory_path() / "nkx_test_validator";
    fs::create_directories(temp_dir / "cursors");

    // 1. Invalid (missing index.theme)
    auto result_invalid = ThemeValidator::validate(temp_dir.string());
    assert(result_invalid.success == false);
    
    // 2. Add index.theme
    std::vector<std::byte> dummy = {std::byte{0}};
    nekocurx::io::write_file((temp_dir / "index.theme").string(), dummy);
    
    // Still invalid (no cursors)
    auto result_no_cursors = ThemeValidator::validate(temp_dir.string());
    assert(result_no_cursors.success == false);

    // 3. Add valid XCursor magic bytes file
    std::vector<std::byte> valid_bytes = {std::byte{'X'}, std::byte{'c'}, std::byte{'u'}, std::byte{'r'}};
    nekocurx::io::write_file((temp_dir / "cursors" / "left_ptr").string(), valid_bytes);

    auto result_valid = ThemeValidator::validate(temp_dir.string());
    assert(result_valid.success == true);
    assert(result_valid.valid_cursors == 1);

    // 4. Add corrupted cursor
    std::vector<std::byte> corrupted_bytes = {std::byte{'B'}, std::byte{'a'}, std::byte{'d'}};
    nekocurx::io::write_file((temp_dir / "cursors" / "wait").string(), corrupted_bytes);

    auto result_corrupted = ThemeValidator::validate(temp_dir.string());
    assert(result_corrupted.success == true); // Still technically valid overall because left_ptr exists
    assert(result_corrupted.valid_cursors == 1);
    assert(result_corrupted.message.find("corrupted/unknown") != std::string::npos);

    // Cleanup
    fs::remove_all(temp_dir);
}

int main() {
    std::cout << "Running Theme Validator tests...\n";
    test_validator();
    std::cout << "All theme validator tests passed!\n";
    return 0;
}
