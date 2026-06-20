#pragma once

#include <string>
#include <vector>
#include <string_view>
#include <span>

namespace nekocurx::cli {

struct CommandResult {
    int exit_code{0};
    std::string error_message;
};

class Command {
public:
    virtual ~Command() = default;

    [[nodiscard]] virtual std::string_view name() const noexcept = 0;
    [[nodiscard]] virtual std::string_view description() const noexcept = 0;

    virtual CommandResult execute(std::span<const std::string_view> args) = 0;
};

} // namespace nekocurx::cli
