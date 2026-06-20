#pragma once

#include <vector>
#include <cstddef>
#include <filesystem>
#include <optional>
#include <span>

namespace nekocurx::io {

[[nodiscard]] std::optional<std::vector<std::byte>> read_file(const std::filesystem::path& path);
bool write_file(const std::filesystem::path& path, std::span<const std::byte> data);

} // namespace nekocurx::io
