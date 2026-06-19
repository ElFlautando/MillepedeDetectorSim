#pragma once

#include "mps/utils/CommonAlias.hpp"
#include <cstddef>

namespace DataUtils
{
    inline auto get_module_params(const PerParamModuleValue& params, size_t module) -> ModuleValues
    {
        ModuleValues result;
        result.reserve(params.size());
        for (const auto& [par_name, param_family] : params)
        {
            result.push_back(param_family.at(module));
        }
        return result;
    }

    auto add(const PerParamModulePair& lhs, const PerParamModulePair& rhs) -> PerParamModulePair;
    auto sub(const PerParamModulePair& lhs, const PerParamModulePair& rhs) -> PerParamModulePair;
} // namespace DataUtils
