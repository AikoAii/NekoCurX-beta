#pragma once

#include <string>
#include <string_view>

namespace nekocurx::parser {

// Minimalistic explicit error result.
// Using a struct holding the value and a bool is simpler and clearer 
// than std::variant for this limited scope.
template <typename T>
struct ParseResult {
    bool success{false};
    T value{};
    std::string error_message;

    [[nodiscard]] static ParseResult<T> ok(T val) {
        return ParseResult<T>{true, std::move(val), ""};
    }

    [[nodiscard]] static ParseResult<T> fail(std::string_view msg) {
        return ParseResult<T>{false, T{}, std::string(msg)};
    }
};

} // namespace nekocurx::parser
