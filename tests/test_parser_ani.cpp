#include "nekocurx/parser/ani.hpp"
#include <cassert>
#include <iostream>
#include <vector>

using namespace nekocurx::parser;

constexpr uint32_t fourcc(char a, char b, char c, char d) {
    return (static_cast<uint32_t>(a) |
           (static_cast<uint32_t>(b) << 8) |
           (static_cast<uint32_t>(c) << 16) |
           (static_cast<uint32_t>(d) << 24));
}

void test_ani_parse() {
    std::vector<std::byte> mock;
    auto add_32 = [&mock](uint32_t v) {
        mock.push_back(static_cast<std::byte>(v & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 8) & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 16) & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 24) & 0xFF));
    };

    // RIFF Header
    add_32(fourcc('R', 'I', 'F', 'F'));
    add_32(36 + 8 + 4); // File size
    add_32(fourcc('A', 'C', 'O', 'N'));
    
    // anih Chunk
    add_32(fourcc('a', 'n', 'i', 'h'));
    add_32(36); // Chunk size
    add_32(36); // cbSizeOf
    add_32(5);  // cFrames
    add_32(5);  // cSteps
    add_32(0);  // cx
    add_32(0);  // cy
    add_32(0);  // cBitCount
    add_32(0);  // cPlanes
    add_32(6);  // JifRate (6 * 1000 / 60 = 100ms)
    add_32(1);  // fl (Icon flag)

    auto result = ANIParser::parse(mock);
    assert(result.success);
    assert(result.value.frames().size() == 5);
    
    const auto& frame = result.value.frames()[0];
    assert(frame.delay == std::chrono::milliseconds(100));
}

int main() {
    std::cout << "Running ANI Parser tests...\n";
    test_ani_parse();
    std::cout << "All parser tests passed!\n";
    return 0;
}
