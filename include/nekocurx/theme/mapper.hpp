#pragma once
#include "nekocurx/theme/models.hpp"

namespace nekocurx::theme {

class Mapper {
public:
    static MappedTheme map_roles(const ThemeInfo& info);
};

} // namespace nekocurx::theme
