#pragma once

#include "mps/detectors/DetectorConcept.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/RandomGenerator.hpp"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <vector>

namespace mps
{
    namespace InitParamGen
    {

        constexpr auto MIN_STDDEV = 0.001;
        [[nodiscard]] auto get_initial_parameters(
            const DetectorConcept auto& detector,
            const std::vector<NamedVariable<std::vector<size_t>>> fixed_param_mask,
            double init_sigma) -> PerParamModulePair;

    } // namespace InitParamGen

    auto InitParamGen::get_initial_parameters(const DetectorConcept auto& detector,
                                              std::vector<NamedVariable<std::vector<size_t>>> fixed_param_mask,
                                              const double init_sigma) -> PerParamModulePair

    {
        const auto& params_true = detector.get_params_vec_ref();
        const auto& stddev_true = detector.get_stddev_vec_ref();

        auto init_params = PerParamModuleValue{};
        auto init_stddevs = PerParamModuleValue{};
        init_params.resize(params_true.size());
        init_stddevs.resize(params_true.size());

        for (auto&& [true_param_per_module,
                     init_param_per_module,
                     true_stddev_per_module,
                     init_stddev_per_module,
                     fixed_modules] :
             std::ranges::views::zip(params_true, init_params, stddev_true, init_stddevs, fixed_param_mask))
        {
            init_param_per_module.reserve(true_param_per_module.size());
            init_stddev_per_module.reserve(true_stddev_per_module.size());

            std::ranges::transform(
                std::ranges::views::enumerate(true_param_per_module),
                std::back_inserter(init_param_per_module),
                [&fixed_modules, init_sigma](const auto& true_val_enum)
                {
                    const auto& [module_idx, true_val] = true_val_enum;

                    return true_val + (std::ranges::find(fixed_modules.second, module_idx) == fixed_modules.second.end()
                                           ? RandomGenerator::sample_normal(0.0, init_sigma)
                                           : 0.0);
                });

            std::ranges::transform(
                std::ranges::views::enumerate(true_stddev_per_module),
                std::back_inserter(init_stddev_per_module),
                [&fixed_modules](const auto& true_val_enum)
                {
                    const auto& [module_idx, true_val] = true_val_enum;

                    return (std::ranges::find(fixed_modules.second, module_idx) == fixed_modules.second.end())
                               ? true_val
                               : -std::max(MIN_STDDEV, true_val);
                });
        }

        return { init_params, init_stddevs };
    }

} // namespace mps
