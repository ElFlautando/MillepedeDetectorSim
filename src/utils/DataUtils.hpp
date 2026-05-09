#pragma once

#include "CommonAlias.hpp"
#include <cstddef>
#include <ranges>

namespace DataUtils
{
    auto get_module_params(const PerParamModuleValue& params, size_t module) -> ModuleValues;

    PerParamModulePair add(const PerParamModulePair& lhs, const PerParamModulePair& rhs);
    PerParamModulePair sub(const PerParamModulePair& lhs, const PerParamModulePair& rhs);
} // namespace DataUtils

auto DataUtils::get_module_params(const PerParamModuleValue& params, size_t module) -> ModuleValues
{
    ModuleValues result;
    result.reserve(params.size());
    for (const auto& param_family : params)
    {
        result.push_back(param_family[module]);
    }
    return result;
}
