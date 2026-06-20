#include "nekocurx/core/cursor.hpp"
#include "nekocurx/core/image.hpp"
#include <cassert>
#include <iostream>

using namespace nekocurx::core;

void test_image_creation() {
    Image img(32, 32);
    assert(img.width() == 32);
    assert(img.height() == 32);
    assert(!img.is_empty());
    assert(img.pixels().size() == 1024);
}

void test_pixel_access() {
    Image img(2, 2);
    img.pixel_at(0, 0) = Pixel{255, 0, 0, 255}; // Red
    img.pixel_at(1, 1) = Pixel{0, 255, 0, 255}; // Green

    assert(img.pixels()[0].r == 255);
    assert(img.pixels()[3].g == 255);

    bool caught = false;
    try {
        img.pixel_at(2, 2);
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);
}

void test_cursor() {
    Cursor cursor;
    assert(cursor.is_empty());
    assert(!cursor.is_animated());

    Image img(32, 32);
    cursor.add_frame(CursorFrame{std::move(img), Point{16, 16}, std::chrono::milliseconds(50)});
    assert(!cursor.is_empty());
    assert(!cursor.is_animated());

    Image img2(32, 32);
    cursor.add_frame(CursorFrame{std::move(img2), Point{16, 16}, std::chrono::milliseconds(50)});
    assert(cursor.is_animated());
}

int main() {
    std::cout << "Running core tests...\n";
    test_image_creation();
    test_pixel_access();
    test_cursor();
    std::cout << "All core tests passed!\n";
    return 0;
}
