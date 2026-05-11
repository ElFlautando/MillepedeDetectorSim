#pragma once

#include "mps/json/ConfigStructure.hpp"

#include <string>
#include <vector>

#ifdef HAS_CLI
#include "mps/detector_utils/DetectorTypes.hpp"
#include <optional>
#include <string_view>
#endif

namespace mps::DetectorUtils
{

    auto get_param_names(const DetectorSpec& spec) -> std::vector<std::string>;

#ifdef HAS_CLI
    auto get_type(std::string_view type_str) -> std::optional<DetectorType>;
    void list_types();
#endif

} // namespace mps::DetectorUtils
