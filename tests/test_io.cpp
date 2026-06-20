#include "nekocurx/io/buffer_reader.hpp"
#include <cassert>
#include <iostream>
#include <array>

using namespace nekocurx::io;

void test_buffer_reader() {
    std::array<std::byte, 8> data = {
        std::byte{0x01}, std::byte{0x02}, std::byte{0x03}, std::byte{0x04},
        std::byte{0x05}, std::byte{0x06}, std::byte{0x07}, std::byte{0x08}
    };

    BufferReader reader(data);
    
    assert(reader.remaining() == 8);
    assert(!reader.is_eof());

    auto val32 = reader.read_le<uint32_t>();
    assert(val32.has_value());
    // 0x04030201
    assert(*val32 == 0x04030201);
    
    assert(reader.offset() == 4);
    
    auto val16 = reader.read_be<uint16_t>();
    assert(val16.has_value());
    // 0x0506
    assert(*val16 == 0x0506);
    
    auto bytes = reader.read_bytes(2);
    assert(bytes.has_value());
    assert(bytes->size() == 2);
    assert((*bytes)[0] == std::byte{0x07});
    
    assert(reader.is_eof());
    
    auto val8 = reader.read_le<uint8_t>();
    assert(!val8.has_value());
}

int main() {
    std::cout << "Running IO tests...\n";
    test_buffer_reader();
    std::cout << "All IO tests passed!\n";
    return 0;
}
