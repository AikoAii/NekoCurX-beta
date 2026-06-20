#include "nekocurx/converter/converter.hpp"
#include "nekocurx/parser/xcursor.hpp"
#include "nekocurx/parser/cur.hpp"
#include "nekocurx/parser/ani.hpp"
#include "nekocurx/writer/xcursor.hpp"

namespace nekocurx::converter {

Format ConverterService::detect_format(std::span<const std::byte> data) {
    if (data.size() >= 4) {
        if (data[0] == std::byte{'X'} && data[1] == std::byte{'c'} && 
            data[2] == std::byte{'u'} && data[3] == std::byte{'r'}) {
            return Format::XCursor;
        }
        if (data[0] == std::byte{0} && data[1] == std::byte{0} && 
            data[2] == std::byte{2} && data[3] == std::byte{0}) {
            return Format::CUR;
        }
        if (data[0] == std::byte{'R'} && data[1] == std::byte{'I'} && 
            data[2] == std::byte{'F'} && data[3] == std::byte{'F'}) {
            return Format::ANI;
        }
    }
    return Format::Unknown;
}

ConvertResult ConverterService::convert(std::span<const std::byte> input_data, Format target_format) {
    Format input_format = detect_format(input_data);
    
    core::Cursor cursor;
    
    // Parse
    if (input_format == Format::XCursor) {
        auto result = parser::XCursorParser::parse(input_data);
        if (!result.success) {
            return ConvertResult{false, "Parser error: " + result.error_message, {}};
        }
        cursor = std::move(result.value);
    } else if (input_format == Format::CUR) {
        auto result = parser::CURParser::parse(input_data);
        if (!result.success) {
            return ConvertResult{false, "Parser error: " + result.error_message, {}};
        }
        cursor = std::move(result.value);
    } else if (input_format == Format::ANI) {
        auto result = parser::ANIParser::parse(input_data);
        if (!result.success) {
            return ConvertResult{false, "Parser error: " + result.error_message, {}};
        }
        cursor = std::move(result.value);
    } else {
        return ConvertResult{false, "Unsupported input format", {}};
    }
    
    // Write
    std::vector<std::byte> out_buffer;
    if (target_format == Format::XCursor) {
        auto result = writer::XCursorWriter::write(cursor, out_buffer);
        if (!result.success) {
            return ConvertResult{false, "Writer error: " + result.error_message, {}};
        }
    } else {
        return ConvertResult{false, "Unsupported target format", {}};
    }
    
    return ConvertResult{true, "", std::move(out_buffer)};
}

} // namespace nekocurx::converter
