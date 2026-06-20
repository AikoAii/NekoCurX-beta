#include "nekocurx/parser/ani.hpp"
#include "nekocurx/io/buffer_reader.hpp"
#include "nekocurx/parser/cur.hpp"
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
    uint32_t num_steps = 0;
    uint32_t default_rate = 0; // In Jiffies (1/60th of a second)

    std::vector<std::span<const std::byte>> icon_spans;
    std::vector<uint32_t> seq_indices;
    std::vector<uint32_t> rate_jiffies;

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
            auto cSteps = reader.read_le<uint32_t>();
            if (cSteps) num_steps = *cSteps;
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
        } else if (*chunk_id == fourcc('L', 'I', 'S', 'T')) {
            auto list_type = reader.read_le<uint32_t>();
            if (list_type && *list_type == fourcc('f', 'r', 'a', 'm')) {
                size_t list_end = reader.offset() - 4 + *chunk_size;
                while (reader.offset() < list_end && reader.offset() < data.size()) {
                    auto sub_id = reader.read_le<uint32_t>();
                    auto sub_size = reader.read_le<uint32_t>();
                    if (!sub_id || !sub_size) break;

                    if (*sub_id == fourcc('i', 'c', 'o', 'n')) {
                        auto icon_data = reader.read_bytes(*sub_size);
                        if (icon_data) {
                            icon_spans.push_back(*icon_data);
                        }
                    } else {
                        reader.seek(reader.offset() + *sub_size);
                    }
                    if (*sub_size % 2 != 0) reader.seek(reader.offset() + 1);
                }
            } else {
                reader.seek(reader.offset() - 4 + *chunk_size);
            }
        } else if (*chunk_id == fourcc('s', 'e', 'q', ' ')) {
            uint32_t seq_count = *chunk_size / 4;
            for (uint32_t i = 0; i < seq_count; ++i) {
                auto index = reader.read_le<uint32_t>();
                if (index) seq_indices.push_back(*index);
            }
        } else if (*chunk_id == fourcc('r', 'a', 't', 'e')) {
            uint32_t rate_count = *chunk_size / 4;
            for (uint32_t i = 0; i < rate_count; ++i) {
                auto r = reader.read_le<uint32_t>();
                if (r) rate_jiffies.push_back(*r);
            }
        } else {
            // Unhandled chunk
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

    auto jiffies_to_ms = [](uint32_t j) { return std::chrono::milliseconds((j * 1000) / 60); };

    uint32_t steps = (num_steps > 0) ? num_steps : num_frames;

    for (uint32_t i = 0; i < steps; ++i) {
        uint32_t icon_idx = i;
        if (i < seq_indices.size()) {
            icon_idx = seq_indices[i];
        }

        if (icon_idx >= icon_spans.size()) {
            return ParseResult<core::Cursor>::fail("Invalid ANI file: missing frames in LIST");
        }

        uint32_t frame_rate = default_rate;
        if (i < rate_jiffies.size()) {
            frame_rate = rate_jiffies[i];
        }

        auto cur_result = CURParser::parse(icon_spans[icon_idx]);
        if (!cur_result.success || cur_result.value.frames().empty()) {
            return ParseResult<core::Cursor>::fail("Invalid ANI file: failed to decode embedded CUR payload: " + cur_result.error_message);
        }

        auto frame = std::move(cur_result.value.frames()[0]);
        frame.delay = jiffies_to_ms(frame_rate);
        
        cursor.add_frame(std::move(frame));
    }

    return ParseResult<core::Cursor>::ok(std::move(cursor));
}

} // namespace nekocurx::parser
