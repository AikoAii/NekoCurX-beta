#include "nekocurx/writer/xcursor.hpp"
#include "nekocurx/io/buffer_writer.hpp"

namespace nekocurx::writer {

constexpr uint32_t XCURSOR_MAGIC = 0x72756358; // "Xcur"
constexpr uint32_t XCURSOR_IMAGE_TYPE = 0xfffd0002;

WriteResult XCursorWriter::write(const core::Cursor& cursor, std::vector<std::byte>& out_buffer) {
    if (cursor.is_empty()) {
        return WriteResult::fail("Cannot write empty cursor");
    }

    io::BufferWriter bw;
    
    // Header
    bw.write_le<uint32_t>(XCURSOR_MAGIC);
    bw.write_le<uint32_t>(16); // Header size
    bw.write_le<uint32_t>(0x00010000); // Version
    
    auto frames = cursor.frames();
    uint32_t toc_size = static_cast<uint32_t>(frames.size());
    bw.write_le<uint32_t>(toc_size);
    
    // Remember TOC start offset so we can overwrite positions later
    size_t toc_start = bw.size();
    
    // Write placeholder TOC
    for (uint32_t i = 0; i < toc_size; ++i) {
        bw.write_le<uint32_t>(XCURSOR_IMAGE_TYPE);
        bw.write_le<uint32_t>(frames[i].image.width()); // nominal size subtype
        bw.write_le<uint32_t>(0); // placeholder position
    }
    
    // Write chunks
    for (uint32_t i = 0; i < toc_size; ++i) {
        const auto& frame = frames[i];
        const auto& img = frame.image;
        
        // Update TOC position
        uint32_t current_pos = static_cast<uint32_t>(bw.size());
        bw.overwrite_le_at(toc_start + i * 12 + 8, current_pos);
        
        uint32_t chunk_header_size = 36;
        bw.write_le<uint32_t>(chunk_header_size);
        bw.write_le<uint32_t>(XCURSOR_IMAGE_TYPE);
        bw.write_le<uint32_t>(img.width()); // Subtype
        bw.write_le<uint32_t>(1); // Version
        
        bw.write_le<uint32_t>(img.width());
        bw.write_le<uint32_t>(img.height());
        bw.write_le<uint32_t>(frame.hotspot.x);
        bw.write_le<uint32_t>(frame.hotspot.y);
        bw.write_le<uint32_t>(static_cast<uint32_t>(frame.delay.count()));
        
        // Write ARGB pixels
        for (uint32_t y = 0; y < img.height(); ++y) {
            for (uint32_t x = 0; x < img.width(); ++x) {
                const auto& p = img.pixel_at(x, y);
                uint32_t argb = (p.a << 24) | (p.r << 16) | (p.g << 8) | p.b;
                bw.write_le<uint32_t>(argb);
            }
        }
    }
    
    out_buffer = std::vector<std::byte>(bw.buffer().begin(), bw.buffer().end());
    return WriteResult::ok();
}

} // namespace nekocurx::writer
