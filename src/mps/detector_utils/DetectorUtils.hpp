#pragma once

#include "mps/detector_utils/DetectorTypes.hpp"
#include <optional>
#include <string_view>

namespace mps::DetectorUtils
{

    auto get_type(std::string_view type_str) -> std::optional<DetectorType>;
    void list_types();

} // namespace mps::DetectorUtils
