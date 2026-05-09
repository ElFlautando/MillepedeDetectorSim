#pragma once

#include "ConfigStructure.hpp"
#include "DetectorTypes.hpp"

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace DetectorUtils
{

    auto get_param_names(const DetectorSpec& spec) -> std::vector<std::string>;
    auto get_type(std::string_view type_str) -> std::optional<DetectorType>;
    void list_types();

} // namespace DetectorUtils
