#include "SimpleDetector.hpp"
#include "CommonAlias.hpp"
#include "MilleEntry.hpp"

#include <cstddef>
#include <print>

auto SimpleDetector::y_response(size_t module_idx, double y_real) const -> double
{
    // const auto b_val =
    //     RandomGenerator::sample_normal(get_params_vec_ref()[0][module_idx], get_stddev_vec_ref()[0][module_idx]);
    auto b_val = get_params_vec_ref()[0][module_idx];
    return y_real + b_val;
}

auto SimpleDetector::get_mille_point(double y_meas,
                                     [[maybe_unused]] double y_0,
                                     size_t module_idx,
                                     const LocalDerivatives& loc_derivs_inner,
                                     [[maybe_unused]] double sigma) const -> millepede::MilleDataPoint
{
    auto label_base = static_cast<int>(module_idx * get_num_params());
    auto derivatives = GlobalLabeledDerivatives{ { label_base + 1, 1.0F } };

    auto r_meas = y_meas - y_response(module_idx, y_0);

    return millepede::MilleDataPoint{
        .locals = loc_derivs_inner, .globals = derivatives, .measurement = static_cast<float>(r_meas), .sigma = 0.1F
    };
};

auto SimpleDetector::get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) const -> double
{
    return y_meas - param_init_vals[0];
}
