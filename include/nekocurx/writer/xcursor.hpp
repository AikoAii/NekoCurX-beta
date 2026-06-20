#pragma once

#include "nekocurx/core/cursor.hpp"
#include "nekocurx/writer/result.hpp"
#include <vector>
#include <cstddef>

namespace nekocurx::writer {

class XCursorWriter {
public:
    // Serializes a core::Cursor into an XCursor binary blob.
    [[nodiscard]] static WriteResult write(const core::Cursor& cursor, std::vector<std::byte>& out_buffer);
};

} // namespace nekocurx::writer
