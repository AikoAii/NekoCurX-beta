#include "nekocurx/parser/cur.hpp"
#include "nekocurx/io/buffer_reader.hpp"
#include <vector>

namespace nekocurx::parser {

struct IconDirEntry {
    uint8_t width;
    uint8_t height;
    uint8_t color_count;
    uint8_t reserved;
    uint16_t xhot;
    uint16_t yhot;
    uint32_t bytes_in_res;
    uint32_t image_offset;
};

ParseResult<core::Cursor> CURParser::parse(std::span<const std::byte> data) {
    io::BufferReader reader(data);

    // 1. Read ICONDIR
    auto reserved = reader.read_le<uint16_t>();
    auto type = reader.read_le<uint16_t>();
    auto count = reader.read_le<uint16_t>();

    if (!reserved || !type || !count) {
        return ParseResult<core::Cursor>::fail("Truncated ICONDIR header");
    }

    if (*reserved != 0 || *type != 2) {
        return ParseResult<core::Cursor>::fail("Invalid CUR magic bytes (not a cursor)");
    }

    // 2. Read ICONDIRENTRYs
    std::vector<IconDirEntry> entries;
    for (uint16_t i = 0; i < *count; ++i) {
        auto w = reader.read_le<uint8_t>();
        auto h = reader.read_le<uint8_t>();
        auto c = reader.read_le<uint8_t>();
        auto res = reader.read_le<uint8_t>();
        auto xhot = reader.read_le<uint16_t>();
        auto yhot = reader.read_le<uint16_t>();
        auto size = reader.read_le<uint32_t>();
        auto offset = reader.read_le<uint32_t>();

        if (!w || !h || !c || !res || !xhot || !yhot || !size || !offset) {
            return ParseResult<core::Cursor>::fail("Truncated ICONDIRENTRY");
        }

        entries.push_back({*w, *h, *c, *res, *xhot, *yhot, *size, *offset});
    }

    core::Cursor cursor;

    // 3. Read Images (DIB only for now)
    for (const auto& entry : entries) {
        if (!reader.seek(entry.image_offset)) {
            return ParseResult<core::Cursor>::fail("Invalid image offset");
        }

        // Read BITMAPINFOHEADER
        auto header_size = reader.read_le<uint32_t>();
        if (!header_size) return ParseResult<core::Cursor>::fail("Truncated DIB header size");

        if (*header_size != 40) {
            // PNG or other header sizes not supported in this iteration
            return ParseResult<core::Cursor>::fail("Unsupported DIB header size or PNG payload");
        }

        auto width = reader.read_le<int32_t>();
        auto height = reader.read_le<int32_t>();
        auto planes = reader.read_le<uint16_t>();
        auto bpp = reader.read_le<uint16_t>();

        if (!width || !height || !planes || !bpp) {
            return ParseResult<core::Cursor>::fail("Truncated DIB metadata");
        }

        // Skip remaining header fields
        reader.seek(entry.image_offset + *header_size);

        if (*bpp != 32) {
            return ParseResult<core::Cursor>::fail("Only 32-bit uncompressed DIBs are currently supported");
        }

        if (*width < 0 || *height < 0) {
            return ParseResult<core::Cursor>::fail("Negative DIB dimensions not supported");
        }

        // Height is doubled because it contains both XOR and AND masks
        uint32_t actual_height = static_cast<uint32_t>(*height) / 2;
        uint32_t actual_width = static_cast<uint32_t>(*width);

        if (actual_height > 1024 || actual_width > 1024) {
            return ParseResult<core::Cursor>::fail("Image dimensions too large");
        }

        core::Image image(actual_width, actual_height);

        // Read XOR mask (32-bit BGRA pixels). Bottom-up by default in DIB.
        for (int32_t y = static_cast<int32_t>(actual_height) - 1; y >= 0; --y) {
            for (uint32_t x = 0; x < actual_width; ++x) {
                auto bgra = reader.read_le<uint32_t>();
                if (!bgra) return ParseResult<core::Cursor>::fail("Truncated XOR mask");
                
                uint8_t b = *bgra & 0xFF;
                uint8_t g = (*bgra >> 8) & 0xFF;
                uint8_t r = (*bgra >> 16) & 0xFF;
                uint8_t a = (*bgra >> 24) & 0xFF;

                image.pixel_at(x, static_cast<uint32_t>(y)) = core::Pixel{r, g, b, a};
            }
        }

        // Note: We skip processing the AND mask for 32-bit images because the alpha channel 
        // in the XOR mask usually contains the definitive transparency information.

        core::CursorFrame frame{
            std::move(image),
            core::Point{entry.xhot, entry.yhot},
            std::chrono::milliseconds(0) // Static cursors have no delay
        };
        cursor.add_frame(std::move(frame));
    }

    if (cursor.is_empty()) {
        return ParseResult<core::Cursor>::fail("No valid images parsed");
    }

    return ParseResult<core::Cursor>::ok(std::move(cursor));
}

} // namespace nekocurx::parser
