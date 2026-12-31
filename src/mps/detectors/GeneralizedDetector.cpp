#include "GeneralizedDetector.hpp"
#include "mps/data/EventData.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/RandomGenerator.hpp"
#include <cmath>
#include <cstddef>
#include <fmt/base.h>
#include <fmt/ranges.h>
#include <ranges>
#include <utility>
#include <vector>

namespace mps
{

    auto LinearDetector::y_response(size_t module_idx, double y_real) const -> double
    {
        constexpr auto par_name_a = par_names[0];
        constexpr auto par_name_b = par_names[1];
        const auto a_val = RandomGenerator::sample_normal(get_params_vec_ref(par_name_a)[module_idx],
                                                          get_stddev_vec_ref(0)[module_idx]);
        const auto b_val = RandomGenerator::sample_normal(get_params_vec_ref(par_name_b)[module_idx],
                                                          get_stddev_vec_ref(1)[module_idx]);

        return (a_val * y_real) + b_val;
    }

    auto LinearDetector::get_transformed_parameters(
        std::tuple<const PerParamModuleValue&, const PerParamModuleValue&> params_stddev_pair) const
        -> PerParamModulePair
    {

        // TODO : remove magic number
        constexpr auto MIN_STDDEV_T = 0.001;

        constexpr auto par_name_a = par_names[0];
        constexpr auto par_name_b = par_names[1];

        const auto& [params_vec, stddev_vec] = params_stddev_pair;

        auto transformed_params =
            par_names |
            std::views::transform([](auto name) -> auto { return std::pair{ name, std::vector<double>{} }; }) |
            std::ranges::to<PerParamModuleValue>();
        auto transformed_stddevs = transformed_params;

        for (const auto [a_val, a_stddev, b_val, b_stddev] : std::ranges::views::zip(params_vec.at(par_name_a),
                                                                                     stddev_vec.at(par_name_a),
                                                                                     params_vec.at(par_name_b),
                                                                                     stddev_vec.at(par_name_b)))
        {
            const auto g_a = 1 / a_val;
            const auto g_a_stddev = a_stddev * (a_val * a_val);
            transformed_params.at(par_name_a).push_back(g_a);
            transformed_stddevs.at(par_name_a).push_back(std::copysign(std::max(g_a_stddev, MIN_STDDEV_T), a_stddev));

            transformed_params.at(par_name_b).push_back(b_val * g_a);
            const auto stddev_b_t = std::sqrt(std::pow(b_stddev * g_a, 2) + std::pow(b_val * g_a_stddev, 2));
            transformed_stddevs.at(par_name_b).push_back(std::copysign(std::max(stddev_b_t, MIN_STDDEV_T), b_stddev));
        }

        return std::pair{ transformed_params, transformed_stddevs };
    }

    auto LinearDetector::get_transformed_parameters() const -> PerParamModulePair
    {
        return get_transformed_parameters(std::tie(get_params_vec_ref(), get_stddev_vec_ref()));
    }

    auto LinearDetector::get_inverse_transformed_parameters(
        std::tuple<const PerParamModuleValue&, const PerParamModuleValue&> params_stddev_pair) const
        -> PerParamModulePair
    {
        return get_transformed_parameters(params_stddev_pair);
    }

    void LinearDetector::get_mille_point(const ModuleData& module_data,
                                         centipede::EntryPoint<>& entrypoint,
                                         double /*sigma*/) const
    {
        entrypoint.reset();

        // const static auto x_err = module_width_ / std::sqrt(12);

        entrypoint.reserve_locals(2)
            .reserve_globals(2)
            .add_local(module_data.x * -1, module_data.x_err)
            .add_local(-1, 0.F)
            .add_global(get_global_idx("a", module_data.module_id), module_data.y, module_data.y_err)
            .add_global(get_global_idx("b", module_data.module_id), 1.0, 0.);
    };

    auto LinearDetector::get_global_idx(std::string_view par_name, std::size_t module_id) const -> std::size_t
    {
        if (par_name == "a")
        {
            return (module_id * get_num_params()) + 1;
        }
        if (par_name == "b")
        {
            return (module_id * get_num_params()) + 2;
        }
        throw std::runtime_error(std::format("Unrecognized parameter name {:?} for linear model", par_name));
    }

    auto LinearDetector::get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) -> double
    {
        return (y_meas - param_init_vals[1]) / param_init_vals[0];
    }
} // namespace mps
