#include "nekocurx/parser/xcursor.hpp"
#include "nekocurx/io/buffer_reader.hpp"
#include <vector>

namespace nekocurx::parser {

// XCursor chunk types
constexpr uint32_t XCURSOR_IMAGE_TYPE = 0xfffd0002;

struct TocEntry {
    uint32_t type;
    uint32_t subtype;
    uint32_t position;
};

ParseResult<core::Cursor> XCursorParser::parse(std::span<const std::byte> data) {
    io::BufferReader reader(data);

    // 1. Read Header
    // Magic: "Xcur" (0x72756358 in little endian)
    auto magic = reader.read_le<uint32_t>();
    if (!magic || *magic != 0x72756358) {
        return ParseResult<core::Cursor>::fail("Invalid XCursor magic bytes");
    }

    auto header_size = reader.read_le<uint32_t>();
    if (!header_size) return ParseResult<core::Cursor>::fail("Truncated header size");

    auto version = reader.read_le<uint32_t>();
    if (!version) return ParseResult<core::Cursor>::fail("Truncated version");

    auto toc_size = reader.read_le<uint32_t>();
    if (!toc_size) return ParseResult<core::Cursor>::fail("Truncated TOC size");

    // 2. Read TOC
    std::vector<TocEntry> toc;
    for (uint32_t i = 0; i < *toc_size; ++i) {
        auto type = reader.read_le<uint32_t>();
        auto subtype = reader.read_le<uint32_t>();
        auto position = reader.read_le<uint32_t>();

        if (!type || !subtype || !position) {
            return ParseResult<core::Cursor>::fail("Truncated TOC entry");
        }

        toc.push_back({*type, *subtype, *position});
    }

    core::Cursor cursor;

    // 3. Read Chunks
    for (const auto& entry : toc) {
        if (entry.type != XCURSOR_IMAGE_TYPE) {
            continue; // Skip unknown/non-image chunks
        }

        if (!reader.seek(entry.position)) {
            return ParseResult<core::Cursor>::fail("Invalid chunk position offset");
        }

        // Read chunk header
        auto chunk_header_size = reader.read_le<uint32_t>();
        auto chunk_type = reader.read_le<uint32_t>();
        auto chunk_subtype = reader.read_le<uint32_t>();
        auto chunk_version = reader.read_le<uint32_t>();

        if (!chunk_header_size || !chunk_type || !chunk_subtype || !chunk_version) {
            return ParseResult<core::Cursor>::fail("Truncated chunk header");
        }

        auto width = reader.read_le<uint32_t>();
        auto height = reader.read_le<uint32_t>();
        auto xhot = reader.read_le<uint32_t>();
        auto yhot = reader.read_le<uint32_t>();
        auto delay = reader.read_le<uint32_t>();

        if (!width || !height || !xhot || !yhot || !delay) {
            return ParseResult<core::Cursor>::fail("Truncated image chunk metadata");
        }

        // Guard against massive images to prevent OOM
        if (*width > 1024 || *height > 1024) {
             return ParseResult<core::Cursor>::fail("Image dimensions too large");
        }

        core::Image image(*width, *height);

        // Read ARGB pixels
        for (uint32_t y = 0; y < *height; ++y) {
            for (uint32_t x = 0; x < *width; ++x) {
                auto pixel_data = reader.read_le<uint32_t>();
                if (!pixel_data) {
                    return ParseResult<core::Cursor>::fail("Truncated pixel data");
                }

                // XCursor pixels are ARGB (little-endian: B, G, R, A)
                uint8_t a = (*pixel_data >> 24) & 0xFF;
                uint8_t r = (*pixel_data >> 16) & 0xFF;
                uint8_t g = (*pixel_data >> 8) & 0xFF;
                uint8_t b = *pixel_data & 0xFF;

                image.pixel_at(x, y) = core::Pixel{r, g, b, a};
            }
        }

        core::CursorFrame frame{
            std::move(image),
            core::Point{*xhot, *yhot},
            std::chrono::milliseconds(*delay)
        };
        cursor.add_frame(std::move(frame));
    }

    if (cursor.is_empty()) {
        return ParseResult<core::Cursor>::fail("No valid image chunks found");
    }

    return ParseResult<core::Cursor>::ok(std::move(cursor));
}

} // namespace nekocurx::parser
