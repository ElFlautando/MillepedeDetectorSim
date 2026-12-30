#pragma once

#include "mps/utils/CommonAlias.hpp"
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace mps
{
    namespace ParamConstants
    {
        constexpr auto TRUE_NAME = std::string_view{ "true_val" };
        constexpr auto TRUE_NAME_T = std::string_view{ "true_val_t" };
        constexpr auto INIT_NAME = std::string_view{ "init" };
        constexpr auto INIT_NAME_T = std::string_view{ "init_t" };
        constexpr auto GENERATION_FILENAME_POST = std::string_view{ "input.json" };
        constexpr auto RESULT_NAME = std::string_view{ "result" };
        constexpr auto RESULT_NAME_T = std::string_view{ "result_t" };
        constexpr auto RESULT_FILENAME_POST = std::string_view{ "results.json" };

    } // namespace ParamConstants

    struct PedeResultEntry
    {
        int label{ 0 };
        float value{ 0.F };
        float pre_simga{ 0.F };
        float correction{ 0.F };
        float error{ 0.F };
    };

    // using ParamData = std::vector<NamedVariable<ModuleValues>>;
    using ParamData = std::map<std::string, ModuleValues>;

    struct ParamDataCollection
    {
        std::string detector_name;
        std::unordered_map<std::string, ParamData> data;
    };

    namespace ParamDataIO
    {
        auto transform_to_param_data(const PerParamModuleValue& param_values,
                                     const PerParamModuleValue& stddev_values,
                                     std::span<const std::string> param_names) -> ParamData;

        auto transform_to_param_data(const PerParamModulePair& params_stddevs_pair,
                                     std::span<const std::string> param_names) -> ParamData;

        auto transform_to_param_module_pair(const ParamData& param_data) -> PerParamModulePair;

    } // namespace ParamDataIO
} // namespace mps
