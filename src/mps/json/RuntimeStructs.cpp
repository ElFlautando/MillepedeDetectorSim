#include "mps/json/RuntimeStructs.hpp"
#include "mps/utils/CommonAlias.hpp"
#include <algorithm>
#include <iterator>
#include <ranges>
#include <span>
#include <string>
#include <vector>

namespace mps
{
    auto ParamDataIO::transform_to_param_data(const PerParamModuleValue& param_values,
                                              const PerParamModuleValue& stddev_values,
                                              std::span<const std::string> param_names) -> ParamData
    {
        auto param_data = ParamData{};

        for (const auto& [param_name, param_val, stddev_val] :
             std::ranges::views::zip(param_names, param_values, stddev_values))
        {
            param_data.emplace_back(param_name, param_val);
            param_data.emplace_back(std::string{ param_name } + "_err", stddev_val);
        }

        return param_data;
    }

#ifdef HAS_CLI
    auto ParamDataIO::transform_to_param_data(const PerParamModulePair& params_stddevs_pair,
                                              std::span<const std::string> param_names) -> ParamData
    {
        return ParamDataIO::transform_to_param_data(params_stddevs_pair.first, params_stddevs_pair.second, param_names);
    }

    auto ParamDataIO::transform_to_param_module_pair(const ParamData& param_data) -> PerParamModulePair
    {
        auto param_vals = PerParamModuleValue{};
        auto stddev_vals = PerParamModuleValue{};

        param_vals.reserve(param_data.size() / 2);
        stddev_vals.reserve(param_data.size() / 2);

        std::ranges::transform(param_data | std::views::stride(2),
                               std::back_inserter(param_vals),
                               [](const NamedVariable<ModuleValues>& param_values_per_module)
                               { return param_values_per_module.second; });

        std::ranges::transform(param_data | std::views::drop(1) | std::views::stride(2),
                               std::back_inserter(stddev_vals),
                               [](const NamedVariable<ModuleValues>& stddevs_per_module)
                               { return stddevs_per_module.second; });

        return { param_vals, stddev_vals };
    }
#endif

} // namespace mps
