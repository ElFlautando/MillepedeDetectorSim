#include "GeneralizedDetector.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/RandomGenerator.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <ranges>
#include <utility>
#include <vector>

#ifdef HAS_CLI
#include "mps/utils/RandomGenerator.hpp"
#include <fmt/base.h>
#include <fmt/ranges.h>
#endif

namespace mps
{

    auto GeneralizedDetector::y_response_smeared(size_t module_idx, double y_real) const -> double
    {
        const auto a_val =
            RandomGenerator::sample_normal(get_params_vec_ref()[0][module_idx], get_stddev_vec_ref()[0][module_idx]);
        const auto b_val =
            RandomGenerator::sample_normal(get_params_vec_ref()[1][module_idx], get_stddev_vec_ref()[1][module_idx]);

        return (a_val * y_real) + b_val;
    }

    auto GeneralizedDetector::y_response(size_t module_idx, double y_real) const -> double
    {
        const auto a_val = get_params_vec_ref()[0][module_idx];
        const auto b_val = get_params_vec_ref()[1][module_idx];

        return (a_val * y_real) + b_val;
    }

    auto GeneralizedDetector::get_transformed_parameters(const PerParamModulePair& params_stddev_pair) const
        -> PerParamModulePair
    {

        // TODO : remove magic number
        constexpr auto MIN_STDDEV_T = 0.001;

        const auto& params_vec = params_stddev_pair.first;
        const auto& stddev_vec = params_stddev_pair.second;

        auto transformed_params = PerParamModuleValue(get_num_params());
        auto transformed_stddevs = PerParamModuleValue(get_num_params());

        for (const auto [a_val, a_stddev, b_val, b_stddev] :
             std::ranges::views::zip(params_vec[0], stddev_vec[0], params_vec[1], stddev_vec[1]))
        {
            const auto g_a = 1 / a_val;
            const auto g_a_stddev = a_stddev * (a_val * a_val);
            transformed_params[0].push_back(g_a);
            transformed_stddevs[0].push_back(std::copysign(std::max(g_a_stddev, MIN_STDDEV_T), a_stddev));

            transformed_params[1].push_back(b_val * g_a);
            const auto stddev_b_t = std::sqrt(std::pow(b_stddev * g_a, 2) + std::pow(b_val * g_a_stddev, 2));
            transformed_stddevs[1].push_back(std::copysign(std::max(stddev_b_t, MIN_STDDEV_T), b_stddev));
        }

        return std::pair{ transformed_params, transformed_stddevs };
    }

    auto GeneralizedDetector::get_transformed_parameters() const -> PerParamModulePair
    {
        return get_transformed_parameters(std::pair{ get_params_vec_ref(), get_stddev_vec_ref() });
    }

    auto GeneralizedDetector::get_inverse_transformed_parameters(const PerParamModulePair& params_stddev_pair) const
        -> PerParamModulePair
    {
        return get_transformed_parameters(params_stddev_pair);
    }

    void GeneralizedDetector::get_mille_point(double y_meas,
                                              double y_0,
                                              size_t module_idx,
                                              const LocalDerivatives& loc_derivs_inner,
                                              MilleDataPoint& entrypoint,
                                              double sigma) const

    {
        entrypoint.clear();
        auto label_base = static_cast<int>(module_idx * get_num_params());

        entrypoint.locals.emplace_back(loc_derivs_inner[0] * -1);
        entrypoint.locals.emplace_back(loc_derivs_inner[1] * -1);
        entrypoint.globals.emplace_back(label_base + 1, static_cast<float>(y_meas));
        entrypoint.globals.emplace_back(label_base + 2, -1.0F);
        entrypoint.measurement = static_cast<float>(-(y_meas - y_response(module_idx, y_0)));
        entrypoint.sigma = static_cast<float>(sigma);
    };

    auto GeneralizedDetector::get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) -> double
    {
        return (y_meas - param_init_vals[1]) / param_init_vals[0];
    }
} // namespace mps
