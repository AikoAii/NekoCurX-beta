#include "nekocurx/parser/xcursor.hpp"
#include <cassert>
#include <iostream>
#include <vector>

using namespace nekocurx::parser;

void test_xcursor_parse_invalid() {
    std::vector<std::byte> invalid_data{std::byte{0x00}};
    auto result = XCursorParser::parse(invalid_data);
    assert(!result.success);
    assert(result.error_message == "Invalid XCursor magic bytes");
}

void test_xcursor_parse_valid() {
    // Construct a mock 1x1 XCursor in memory
    std::vector<uint32_t> mock;
    // Header
    mock.push_back(0x72756358); // Magic "Xcur"
    mock.push_back(16);         // Header size
    mock.push_back(0x00010000); // Version
    mock.push_back(1);          // TOC size
    
    // TOC Entry
    mock.push_back(0xfffd0002); // Image type
    mock.push_back(1);          // Subtype (nominal size)
    mock.push_back(28);         // Position (header 16 + toc 12 = 28)
    
    // Chunk Header
    mock.push_back(36);         // Chunk header size (metadata size 20 + 16 header = 36)
    mock.push_back(0xfffd0002); // Type
    mock.push_back(1);          // Subtype
    mock.push_back(1);          // Version
    
    // Image Metadata
    mock.push_back(1);          // Width
    mock.push_back(1);          // Height
    mock.push_back(0);          // xhot
    mock.push_back(0);          // yhot
    mock.push_back(50);         // delay
    
    // Pixel Data (ARGB)
    mock.push_back(0xFFFF0000); // Solid Red: A=255, R=255, G=0, B=0

    // Convert uint32_t vector to byte span
    std::span<const std::byte> bytes(reinterpret_cast<const std::byte*>(mock.data()), mock.size() * sizeof(uint32_t));

    auto result = XCursorParser::parse(bytes);
    assert(result.success);
    assert(result.value.is_animated() == false);
    assert(result.value.frames().size() == 1);
    
    const auto& frame = result.value.frames()[0];
    assert(frame.delay == std::chrono::milliseconds(50));
    assert(frame.hotspot.x == 0 && frame.hotspot.y == 0);
    assert(frame.image.width() == 1 && frame.image.height() == 1);
    
    // Verify Pixel
    auto p = frame.image.pixel_at(0, 0);
    assert(p.r == 255);
    assert(p.g == 0);
    assert(p.b == 0);
    assert(p.a == 255);
}

int main() {
    std::cout << "Running XCursor Parser tests...\n";
    test_xcursor_parse_invalid();
    test_xcursor_parse_valid();
    std::cout << "All parser tests passed!\n";
    return 0;
}
