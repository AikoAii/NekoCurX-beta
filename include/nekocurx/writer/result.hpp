#pragma once

#include <string>
#include <string_view>

namespace nekocurx::writer {

struct WriteResult {
    bool success{false};
    std::string error_message;

    [[nodiscard]] static WriteResult ok() {
        return WriteResult{true, ""};
    }

    [[nodiscard]] static WriteResult fail(std::string_view msg) {
        return WriteResult{false, std::string(msg)};
    }
};

} // namespace nekocurx::writer
