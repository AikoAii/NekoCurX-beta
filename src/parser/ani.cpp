#include "nekocurx/parser/ani.hpp"
#include "nekocurx/io/buffer_reader.hpp"
#include <vector>

namespace nekocurx::parser {

// FourCC Helper
constexpr uint32_t fourcc(char a, char b, char c, char d) {
    return (static_cast<uint32_t>(a) |
           (static_cast<uint32_t>(b) << 8) |
           (static_cast<uint32_t>(c) << 16) |
           (static_cast<uint32_t>(d) << 24));
}

ParseResult<core::Cursor> ANIParser::parse(std::span<const std::byte> data) {
    io::BufferReader reader(data);

    // 1. Read RIFF Header
    auto riff_id = reader.read_le<uint32_t>();
    auto file_size = reader.read_le<uint32_t>();
    auto form_type = reader.read_le<uint32_t>();

    if (!riff_id || !file_size || !form_type) {
        return ParseResult<core::Cursor>::fail("Truncated RIFF header");
    }

    if (*riff_id != fourcc('R', 'I', 'F', 'F')) {
        return ParseResult<core::Cursor>::fail("Invalid ANI file: Missing RIFF signature");
    }

    if (*form_type != fourcc('A', 'C', 'O', 'N')) {
        return ParseResult<core::Cursor>::fail("Invalid ANI file: Missing ACON form type");
    }

    // 2. Iterate Chunks looking for 'anih'
    bool found_anih = false;
    uint32_t num_frames = 0;
    uint32_t default_rate = 0; // In Jiffies (1/60th of a second)

    while (reader.offset() < data.size()) {
        auto chunk_id = reader.read_le<uint32_t>();
        auto chunk_size = reader.read_le<uint32_t>();

        if (!chunk_id || !chunk_size) {
            break; // Reached end of valid chunks
        }

        if (*chunk_id == fourcc('a', 'n', 'i', 'h')) {
            // ANI Header
            if (*chunk_size < 36) {
                return ParseResult<core::Cursor>::fail("Truncated anih chunk");
            }
            
            if (!reader.read_le<uint32_t>()) return ParseResult<core::Cursor>::fail("Truncated anih cbSizeOf"); // cbSizeOf
            auto cFrames = reader.read_le<uint32_t>();
            if (!reader.read_le<uint32_t>()) return ParseResult<core::Cursor>::fail("Truncated anih cSteps"); // cSteps
            if (!reader.read_le<uint32_t>()) return ParseResult<core::Cursor>::fail("Truncated anih cx"); // cx
            if (!reader.read_le<uint32_t>()) return ParseResult<core::Cursor>::fail("Truncated anih cy"); // cy
            if (!reader.read_le<uint32_t>()) return ParseResult<core::Cursor>::fail("Truncated anih cBitCount"); // cBitCount
            if (!reader.read_le<uint32_t>()) return ParseResult<core::Cursor>::fail("Truncated anih cPlanes"); // cPlanes
            auto JifRate = reader.read_le<uint32_t>();
            auto fl = reader.read_le<uint32_t>();

            if (!fl) {
                return ParseResult<core::Cursor>::fail("Failed to parse anih chunk fully");
            }

            found_anih = true;
            num_frames = *cFrames;
            default_rate = *JifRate;
            
            // Skip remaining anih data if any
            reader.seek(reader.offset() - 36 + *chunk_size);
        } else {
            // Unhandled chunk (like LIST), skip it
            reader.seek(reader.offset() + *chunk_size);
        }

        // Padding: if chunk size is odd, skip a byte
        if (*chunk_size % 2 != 0) {
            reader.seek(reader.offset() + 1);
        }
    }

    if (!found_anih) {
        return ParseResult<core::Cursor>::fail("Invalid ANI file: Missing anih chunk");
    }

    if (num_frames == 0) {
        return ParseResult<core::Cursor>::fail("Invalid ANI file: 0 frames");
    }

    core::Cursor cursor;

    // Convert Jiffies (1/60 sec) to milliseconds: rate * (1000 / 60)
    auto delay_ms = std::chrono::milliseconds((default_rate * 1000) / 60);

    // 3. Inject Dummy Frames (Stage 1)
    for (uint32_t i = 0; i < num_frames; ++i) {
        core::CursorFrame dummy_frame{
            core::Image(0, 0), // Empty image
            core::Point{0, 0},
            delay_ms
        };
        cursor.add_frame(std::move(dummy_frame));
    }

    return ParseResult<core::Cursor>::ok(std::move(cursor));
}

} // namespace nekocurx::parser
