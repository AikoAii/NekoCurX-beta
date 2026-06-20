#include "nekocurx/parser/cur.hpp"
#include <cassert>
#include <iostream>
#include <vector>

using namespace nekocurx::parser;

void test_cur_parse() {
    // Construct mock 1x1 32-bit CUR file
    std::vector<std::byte> mock;
    auto add_16 = [&mock](uint16_t v) {
        mock.push_back(static_cast<std::byte>(v & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 8) & 0xFF));
    };
    auto add_32 = [&mock](uint32_t v) {
        mock.push_back(static_cast<std::byte>(v & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 8) & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 16) & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 24) & 0xFF));
    };
    
    // ICONDIR
    add_16(0); // reserved
    add_16(2); // type
    add_16(1); // count
    
    // ICONDIRENTRY
    mock.push_back(std::byte{1}); // width
    mock.push_back(std::byte{1}); // height
    mock.push_back(std::byte{0}); // color count
    mock.push_back(std::byte{0}); // reserved
    add_16(0); // xhot
    add_16(0); // yhot
    add_32(40 + 4 + 4); // size (header + 1 px XOR + 1 px AND padding)
    add_32(22); // offset (6 + 16 = 22)
    
    // BITMAPINFOHEADER
    add_32(40); // size
    add_32(1); // width
    add_32(2); // height (doubled)
    add_16(1); // planes
    add_16(32); // bpp
    add_32(0); // compression
    add_32(0); // image size
    add_32(0); // x ppm
    add_32(0); // y ppm
    add_32(0); // colors used
    add_32(0); // colors important
    
    // XOR Pixel (BGRA: Blue, Green, Red, Alpha)
    mock.push_back(std::byte{0x00}); // B
    mock.push_back(std::byte{0x00}); // G
    mock.push_back(std::byte{0xFF}); // R
    mock.push_back(std::byte{0xFF}); // A
    
    // AND mask (padded to 4 bytes)
    add_32(0);
    
    auto result = CURParser::parse(mock);
    assert(result.success);
    assert(result.value.frames().size() == 1);
    
    const auto& frame = result.value.frames()[0];
    assert(frame.image.width() == 1 && frame.image.height() == 1);
    assert(frame.hotspot.x == 0 && frame.hotspot.y == 0);
    
    auto p = frame.image.pixel_at(0, 0);
    assert(p.r == 255 && p.g == 0 && p.b == 0 && p.a == 255);
}

int main() {
    std::cout << "Running CUR Parser tests...\n";
    test_cur_parse();
    std::cout << "All parser tests passed!\n";
    return 0;
}
