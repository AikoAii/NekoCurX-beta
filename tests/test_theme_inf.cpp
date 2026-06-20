#include "nekocurx/theme/inf_parser.hpp"
#include <cassert>
#include <iostream>
#include <string_view>

using namespace nekocurx::theme;

void test_inf_parse() {
    std::string_view mock_inf = R"(
[Version]
signature="$CHICAGO$"

[Strings]
SCHEME_NAME = "My Awesome Theme"
pointer = "arrow.cur"
help    = "help.ani" ; inline comment
work    = "wait.ani"
    )";

    auto result = INFParser::parse(mock_inf);
    assert(result.has_value());
    assert(result->name == "My Awesome Theme");
    assert(result->role_to_file.size() == 3);
    assert(result->role_to_file.at("pointer") == "arrow.cur");
    assert(result->role_to_file.at("help") == "help.ani");
    assert(result->role_to_file.at("work") == "wait.ani");
}

int main() {
    std::cout << "Running Theme INF Parser tests...\n";
    test_inf_parse();
    std::cout << "All theme tests passed!\n";
    return 0;
}
