#include "GeneralizedDetector.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/RandomGenerator.hpp"

#include <cstddef>
#include <print>
#include <ranges>
#include <utility>
#include <vector>

#ifdef HAS_CLI
#include "mps/utils/RandomGenerator.hpp"
#include <algorithm>
#include <cmath>
#include <fmt/base.h>
#include <fmt/ranges.h>
#include <ranges>
#endif

namespace mps
{

    auto GeneralizedDetector::y_response_smeared(size_t module_idx, double y_real) const -> double
    {
        const auto a_val =
            RandomGenerator::sample_normal(get_params_vec_ref(0)[module_idx], get_stddev_vec_ref(0)[module_idx]);
        const auto b_val =
            RandomGenerator::sample_normal(get_params_vec_ref(1)[module_idx], get_stddev_vec_ref(1)[module_idx]);

        return (a_val * y_real) + b_val;
    }

    auto GeneralizedDetector::y_response(size_t module_idx, double y_real, const PerParamModuleValue& pars) const
        -> double
    {
        const auto a_val = pars.at(get_metadata().param_names[0])[module_idx];
        const auto b_val = pars.at(get_metadata().param_names[1])[module_idx];

        return (a_val * y_real) + b_val;
    }

    auto GeneralizedDetector::get_transformed_parameters(
        std::tuple<const PerParamModuleValue&, const PerParamModuleValue&> params_stddev_pair) const
        -> PerParamModulePair
    {

        // TODO : remove magic number
        constexpr auto MIN_STDDEV_T = 0.001;

        const auto& [params_vec, stddev_vec] = params_stddev_pair;

        const auto& par_names = get_param_names();
        // const auto& par_t_names = par_names |
        //                           std::views::transform([](const auto& name) { return std::format("{}_t", name); }) |
        //                           std::ranges::to<std::vector<std::string>>();

        assert(par_names.size() == 2);

        auto transformed_params =
            par_names |
            std::views::transform([](const auto& name) { return std::pair{ name, std::vector<double>{} }; }) |
            std::ranges::to<PerParamModuleValue>();
        auto transformed_stddevs = transformed_params;

        for (const auto [a_val, a_stddev, b_val, b_stddev] : std::ranges::views::zip(params_vec.at(par_names[0]),
                                                                                     stddev_vec.at(par_names[0]),
                                                                                     params_vec.at(par_names[1]),
                                                                                     stddev_vec.at(par_names[1])))
        {
            const auto g_a = 1 / a_val;
            const auto g_a_stddev = a_stddev * (a_val * a_val);
            transformed_params.at(par_names[0]).push_back(g_a);
            transformed_stddevs.at(par_names[0]).push_back(std::copysign(std::max(g_a_stddev, MIN_STDDEV_T), a_stddev));

            transformed_params.at(par_names[1]).push_back(b_val * g_a);
            const auto stddev_b_t = std::sqrt(std::pow(b_stddev * g_a, 2) + std::pow(b_val * g_a_stddev, 2));
            transformed_stddevs.at(par_names[1]).push_back(std::copysign(std::max(stddev_b_t, MIN_STDDEV_T), b_stddev));
        }

        return std::pair{ transformed_params, transformed_stddevs };
    }

    auto GeneralizedDetector::get_transformed_parameters() const -> PerParamModulePair
    {
        return get_transformed_parameters(std::tie(get_params_vec_ref(), get_stddev_vec_ref()));
    }

    auto GeneralizedDetector::get_inverse_transformed_parameters(
        std::tuple<const PerParamModuleValue&, const PerParamModuleValue&> params_stddev_pair) const
        -> PerParamModulePair
    {
        return get_transformed_parameters(params_stddev_pair);
    }

    void GeneralizedDetector::get_mille_point(double y_meas,
                                              double y_0,
                                              size_t module_idx,
                                              const LocalDerivatives& loc_derivs_inner,
                                              MilleDataPoint& entrypoint,
                                              const PerParamModuleValue& pars,
                                              double sigma) const

    {
        entrypoint.clear();
        auto label_base = static_cast<int>(module_idx * get_num_params());

        const static auto x_err = module_width_ / std::sqrt(12);

        entrypoint.locals.emplace_back(loc_derivs_inner[0] * -1);
        entrypoint.locals.emplace_back(loc_derivs_inner[1] * -1);
        entrypoint.local_errs.emplace_back(x_err);
        entrypoint.local_errs.emplace_back(0.F);
        entrypoint.globals.emplace_back(label_base + 1, static_cast<float>(y_meas));
        entrypoint.globals.emplace_back(label_base + 2, -1.0);
        entrypoint.global_errs.emplace_back(label_base + 1, sigma);
        entrypoint.global_errs.emplace_back(label_base + 2, 0.);
        entrypoint.measurement = static_cast<float>(-(y_meas - y_response(module_idx, y_0, pars)));
        entrypoint.sigma = static_cast<float>(sigma);
    };

    auto GeneralizedDetector::get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) -> double
    {
        return (y_meas - param_init_vals[1]) / param_init_vals[0];
    }
} // namespace mps
