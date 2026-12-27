#include "mps/json/RuntimeStructs.hpp"
#include "mps/utils/CommonAlias.hpp"
#include <format>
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

        for (const auto& param_name : param_names)
        {
            param_data.emplace_back(param_name, param_values.at(param_name));
            param_data.emplace_back(std::format("{}_err", param_name), stddev_values.at(param_name));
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

        auto param_vals = param_data | std::views::stride(2) | std::ranges::to<PerParamModuleValue>();

        auto stddev_vals =
            param_data | std::views::drop(1) | std::views::stride(2) | std::ranges::to<PerParamModuleValue>();

        return { param_vals, stddev_vals };
    }
#endif

} // namespace mps
