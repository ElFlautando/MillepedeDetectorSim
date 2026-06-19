#pragma once

#ifdef HAS_CLI
#include "mps/json/ConfigStructure.hpp"

#include "mps/detector_utils/DetectorTypes.hpp"
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#endif

namespace mps::DetectorUtils
{

#ifdef HAS_CLI
    auto get_type(std::string_view type_str) -> std::optional<DetectorType>;
    void list_types();
#endif

} // namespace mps::DetectorUtils
