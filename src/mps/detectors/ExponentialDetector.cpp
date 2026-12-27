#include "mps/detectors/ExponentialDetector.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/RandomGenerator.hpp"
#include <cmath>
#include <cstddef>

namespace mps
{
    auto ExponentialDetector::y_response(size_t module_idx, double y_real) const -> double
    {
        auto a_val =
            RandomGenerator::sample_normal(get_params_vec_ref(0)[module_idx], get_stddev_vec_ref(0)[module_idx]);
        auto b_val =
            RandomGenerator::sample_normal(get_params_vec_ref(1)[module_idx], get_stddev_vec_ref(1)[module_idx]);

        return a_val * std::exp(b_val * y_real);
    }

    void ExponentialDetector::get_mille_point(const LocalDerivatives& loc_derivs_inner,
                                              centipede::EntryPoint<>& entrypoint,
                                              size_t idx,
                                              double y_meas,
                                              double y_0,
                                              const ModuleValues& initial_params) const
    {
        entrypoint.reset();
        auto a = initial_params[0];
        auto b = initial_params[1];

        const auto loc_deriv_outer = a * b * std::exp(b * y_0);
        const auto label_base = static_cast<int>(idx * get_num_params());

        // FIXME: DRY violation, put formula to centralized funciton
        const auto y_model = a * std::exp(b * y_0);

        entrypoint.reserve_locals(2)
            .reserve_globals(2)
            .add_local(loc_derivs_inner[0] * loc_deriv_outer)
            .add_local(loc_derivs_inner[1] * loc_deriv_outer)
            .add_global(label_base + 1, std::exp(b * y_0))
            .add_global(label_base + 2, y_0 * a * std::exp(b * y_0))
            .set_measurement(y_meas - y_model, 0.1F);
    }
} // namespace mps
