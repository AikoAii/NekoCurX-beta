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

std::vector<std::byte> build_mock_cur() {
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
    
    add_16(0); add_16(2); add_16(1); // ICONDIR
    mock.push_back(std::byte{1}); mock.push_back(std::byte{1}); mock.push_back(std::byte{0}); mock.push_back(std::byte{0});
    add_16(0); add_16(0); add_32(40 + 4 + 4); add_32(22); // ICONDIRENTRY
    
    add_32(40); add_32(1); add_32(2); add_16(1); add_16(32); add_32(0); add_32(0); add_32(0); add_32(0); add_32(0); add_32(0); // BITMAPINFOHEADER
    mock.push_back(std::byte{0x00}); mock.push_back(std::byte{0x00}); mock.push_back(std::byte{0xFF}); mock.push_back(std::byte{0xFF}); // XOR
    add_32(0); // AND
    return mock;
}

void test_ani_parse() {
    std::vector<std::byte> mock;
    auto add_32 = [&mock](uint32_t v) {
        mock.push_back(static_cast<std::byte>(v & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 8) & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 16) & 0xFF));
        mock.push_back(static_cast<std::byte>((v >> 24) & 0xFF));
    };

    auto cur_bytes = build_mock_cur();

    // RIFF Header
    add_32(fourcc('R', 'I', 'F', 'F'));
    add_32(static_cast<uint32_t>(4 + 8 + 36 + 8 + 12 + cur_bytes.size())); // File size (ACON + anih chunk + LIST chunk)
    add_32(fourcc('A', 'C', 'O', 'N'));
    
    // anih Chunk
    add_32(fourcc('a', 'n', 'i', 'h'));
    add_32(36); // Chunk size
    add_32(36); // cbSizeOf
    add_32(1);  // cFrames
    add_32(1);  // cSteps
    add_32(0);  // cx
    add_32(0);  // cy
    add_32(0);  // cBitCount
    add_32(0);  // cPlanes
    add_32(6);  // JifRate (6 * 1000 / 60 = 100ms)
    add_32(1);  // fl (Icon flag)

    // LIST fram chunk
    add_32(fourcc('L', 'I', 'S', 'T'));
    add_32(static_cast<uint32_t>(4 + 8 + cur_bytes.size())); // size (type + 1 chunk header + cur bytes)
    add_32(fourcc('f', 'r', 'a', 'm'));
    
    // icon chunk
    add_32(fourcc('i', 'c', 'o', 'n'));
    add_32(static_cast<uint32_t>(cur_bytes.size()));
    mock.insert(mock.end(), cur_bytes.begin(), cur_bytes.end());
    if (cur_bytes.size() % 2 != 0) mock.push_back(std::byte{0});

    auto result = ANIParser::parse(mock);
    if (!result.success) {
        std::cerr << "Parse failed: " << result.error_message << "\n";
    }
    assert(result.success);
    assert(result.value.frames().size() == 1);
    
    const auto& frame = result.value.frames()[0];
    assert(frame.delay == std::chrono::milliseconds(100));
    assert(frame.image.width() == 1 && frame.image.height() == 1);
}

int main() {
    std::cout << "Running ANI Parser tests...\n";
    test_ani_parse();
    std::cout << "All parser tests passed!\n";
    return 0;
}
