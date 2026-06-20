#include "nekocurx/parser/xcursor.hpp"
#include "nekocurx/writer/xcursor.hpp"
#include <cassert>
#include <iostream>

using namespace nekocurx;

void test_xcursor_roundtrip() {
    core::Cursor cursor;
    core::Image img(2, 2);
    img.pixel_at(0, 0) = core::Pixel{255, 0, 0, 255};
    img.pixel_at(1, 1) = core::Pixel{0, 255, 0, 255};
    
    cursor.add_frame(core::CursorFrame{std::move(img), core::Point{1, 1}, std::chrono::milliseconds(50)});
    
    std::vector<std::byte> buffer;
    auto w_result = writer::XCursorWriter::write(cursor, buffer);
    assert(w_result.success);
    assert(!buffer.empty());
    
    auto p_result = parser::XCursorParser::parse(buffer);
    assert(p_result.success);
    
    const auto& parsed_cursor = p_result.value;
    assert(parsed_cursor.frames().size() == 1);
    
    const auto& frame = parsed_cursor.frames()[0];
    assert(frame.delay == std::chrono::milliseconds(50));
    assert(frame.hotspot.x == 1 && frame.hotspot.y == 1);
    assert(frame.image.width() == 2 && frame.image.height() == 2);
    
    auto p1 = frame.image.pixel_at(0, 0);
    assert(p1.r == 255 && p1.g == 0 && p1.b == 0 && p1.a == 255);
}

int main() {
    std::cout << "Running XCursor Writer tests...\n";
    test_xcursor_roundtrip();
    std::cout << "All writer tests passed!\n";
    return 0;
}
