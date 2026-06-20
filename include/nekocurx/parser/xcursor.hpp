#pragma once

#include "nekocurx/core/cursor.hpp"
#include "nekocurx/parser/result.hpp"
#include <span>
#include <cstddef>

namespace nekocurx::parser {

class XCursorParser {
public:
    // Parses an XCursor binary blob into a format-agnostic core::Cursor.
    [[nodiscard]] static ParseResult<core::Cursor> parse(std::span<const std::byte> data);
};

} // namespace nekocurx::parser
