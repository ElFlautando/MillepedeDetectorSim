#include "ExponentialDetector.hpp"
#include "CommonAlias.hpp"
#include "MilleEntry.hpp"

#include <RandomGenerator.hpp>
#include <cmath>
#include <cstddef>
#include <print>

auto ExponentialDetector::y_response(size_t module_idx, double y_real) const -> double
{
    auto a_val =
        RandomGenerator::sample_normal(get_params_vec_ref()[0][module_idx], get_stddev_vec_ref()[0][module_idx]);
    auto b_val =
        RandomGenerator::sample_normal(get_params_vec_ref()[1][module_idx], get_stddev_vec_ref()[1][module_idx]);

    return a_val * std::exp(b_val * y_real);
}

auto ExponentialDetector::get_mille_point(const LocalDerivatives& loc_derivs_inner,
                                          size_t idx,
                                          double y_meas,
                                          double y_0,
                                          const ModuleValues& initial_params) const -> millepede::MilleDataPoint
{
    auto a = initial_params[0];
    auto b = initial_params[1];

    const auto loc_deriv_outer = a * b * std::exp(b * y_0);
    const auto loc_derivs = LocalDerivatives{ static_cast<float>(loc_derivs_inner[0] * loc_deriv_outer),
                                              static_cast<float>(loc_derivs_inner[1] * loc_deriv_outer) };

    const auto label_base = static_cast<int>(idx * get_num_params());
    const auto glob_derivs = GlobalLabeledDerivatives{ { label_base + 1, std::exp(b * y_0) },
                                                       { label_base + 2, y_0 * a * std::exp(b * y_0) } };

    // FIXME: DRY violation, put formula to centralized funciton
    const auto y_model = a * std::exp(b * y_0);
    const auto residue = static_cast<float>(y_meas - y_model);

    if (loc_deriv_outer != loc_deriv_outer)
    {
        std::println("nan outer: {}", y_0);
    }
    if (residue != residue)
    {
        std::println("z: {}, y_m {}", residue, y_model);
    }

    return millepede::MilleDataPoint{
        .locals = loc_derivs, .globals = glob_derivs, .measurement = residue, .sigma = 0.1F
    };
};
