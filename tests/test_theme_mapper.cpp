#include "nekocurx/theme/mapper.hpp"
#include <cassert>
#include <iostream>

using namespace nekocurx::theme;

void test_mapper() {
    ThemeInfo info;
    info.name = "Test Theme";
    info.role_to_file["pointer"] = "arrow.cur";
    info.role_to_file["unavailiable"] = "no.ani"; // Testing typo alias
    info.role_to_file["custom_cursor"] = "custom.cur"; // Unknown role should be dropped

    MappedTheme mapped = Mapper::map_roles(info);
    
    assert(mapped.name == "Test Theme");
    assert(mapped.linux_role_to_file.size() == 2);
    assert(mapped.linux_role_to_file["left_ptr"] == "arrow.cur");
    assert(mapped.linux_role_to_file["crossed_circle"] == "no.ani");
    assert(mapped.linux_role_to_file.find("custom_cursor") == mapped.linux_role_to_file.end());
}

int main() {
    std::cout << "Running Theme Mapper tests...\n";
    test_mapper();
    std::cout << "All theme mapper tests passed!\n";
    return 0;
}
