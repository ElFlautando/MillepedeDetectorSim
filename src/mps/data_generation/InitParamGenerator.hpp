#pragma once

#include "mps/detectors/DetectorConcept.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/RandomGenerator.hpp"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <vector>

namespace mps::InitParamGen
{
    constexpr auto MIN_STDDEV = 0.001;

    [[nodiscard]] auto get_initial_parameters(const DetectorConcept auto& detector,
                                              std::map<std::string, std::vector<size_t>> fixed_param_mask,
                                              const double init_sigma) -> PerParamModulePair

    {
        const auto& params_true = detector.get_params_vec_ref();
        const auto& stddev_true = detector.get_stddev_vec_ref();

        auto init_params = PerParamModuleValue{};
        auto init_stddevs = PerParamModuleValue{};

        for (const auto& par_name : detector.get_param_names())
        {
            auto& init_par_modules = init_params.try_emplace(par_name).first->second;
            auto& init_std_modules = init_stddevs.try_emplace(par_name).first->second;

            std::ranges::transform(
                std::views::zip(std::views::iota(0), params_true.at(par_name)),
                std::back_inserter(init_par_modules),
                [&fixed_modules = fixed_param_mask.at(par_name), init_sigma](const auto& true_val_enum)
                {
                    const auto& [module_idx, true_val] = true_val_enum;

                    return true_val + (std::ranges::find(fixed_modules, module_idx) == fixed_modules.end()
                                           ? RandomGenerator::sample_normal(0.0, init_sigma)
                                           : 0.0);
                });

            std::ranges::transform(std::views::zip(std::views::iota(0), stddev_true.at(par_name)),
                                   std::back_inserter(init_std_modules),
                                   [&fixed_modules = fixed_param_mask.at(par_name)](const auto& true_val_enum)
                                   {
                                       const auto& [module_idx, true_val] = true_val_enum;

                                       return (std::ranges::find(fixed_modules, module_idx) == fixed_modules.end())
                                                  ? true_val
                                                  : -std::max(MIN_STDDEV, true_val);
                                   });
        }
        return { init_params, init_stddevs };
    }

} // namespace mps::InitParamGen
