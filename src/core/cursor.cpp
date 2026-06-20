#include "nekocurx/core/cursor.hpp"

namespace nekocurx::core {

void Cursor::add_frame(CursorFrame frame) {
    frames_.push_back(std::move(frame));
}

} // namespace nekocurx::core
