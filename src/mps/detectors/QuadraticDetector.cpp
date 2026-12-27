#include "mps/detectors/QuadraticDetector.hpp"
#include "mps/utils/CommonAlias.hpp"

#include "mps/utils/RandomGenerator.hpp"
#include <cstddef>

// NOLINTBEGIN (cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
namespace mps
{
    auto QuadraticDetector::y_response(size_t module_idx, double y_real) const -> double
    {
        auto a_val =
            RandomGenerator::sample_normal(get_params_vec_ref(0)[module_idx], get_stddev_vec_ref(0)[module_idx]);
        auto b_val =
            RandomGenerator::sample_normal(get_params_vec_ref(1)[module_idx], get_stddev_vec_ref(1)[module_idx]);
        auto c_val =
            RandomGenerator::sample_normal(get_params_vec_ref(2)[module_idx], get_stddev_vec_ref(2)[module_idx]);

        return (a_val * a_val * y_real) + (b_val * y_real) + c_val;
    }

    auto QuadraticDetector::y_response_smeared(size_t module_idx, double y_real) const -> double
    {
        auto a_val =
            RandomGenerator::sample_normal(get_params_vec_ref(0)[module_idx], get_stddev_vec_ref(0)[module_idx]);
        auto b_val =
            RandomGenerator::sample_normal(get_params_vec_ref(1)[module_idx], get_stddev_vec_ref(1)[module_idx]);
        auto c_val =
            RandomGenerator::sample_normal(get_params_vec_ref(2)[module_idx], get_stddev_vec_ref(2)[module_idx]);

        return (a_val * a_val * y_real) + (b_val * y_real) + c_val;
    }

    void QuadraticDetector::get_mille_point(double y_meas,
                                            [[maybe_unused]] double y_0,
                                            size_t module_idx,
                                            const LocalDerivatives& loc_derivs_inner,
                                            centipede::EntryPoint<>& entrypoint,
                                            [[maybe_unused]] double sigma) const
    {
        entrypoint.reset();
        const auto a_0 = get_params_vec_ref(0)[module_idx];
        const auto b_0 = get_params_vec_ref(1)[module_idx];

        const auto loc_deriv_outer = (a_0 * a_0) + b_0;

        entrypoint.reserve_locals(2);
        entrypoint.reserve_globals(3);

        entrypoint.add_local(static_cast<float>(loc_derivs_inner[0] * loc_deriv_outer));
        entrypoint.add_local(static_cast<float>(loc_derivs_inner[1] * loc_deriv_outer));

        const auto label_base = static_cast<int>(module_idx * get_num_params());
        entrypoint.add_global(label_base + 1, 2 * a_0 * y_0);
        entrypoint.add_global(label_base + 2, y_0);
        entrypoint.add_global(label_base + 3, 1);

        entrypoint.set_measurement(
            centipede::ValueErrorF(static_cast<float>(y_meas - y_response(module_idx, y_0)), 0.1F));
        // std::println("!!! r_meas: {}", r_meas);
    };

    auto QuadraticDetector::get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) const -> double
    {
        return (y_meas - param_init_vals[2]) / ((param_init_vals[0] * param_init_vals[0]) + param_init_vals[1]);
    }
} // namespace mps
// NOLINTEND (cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
