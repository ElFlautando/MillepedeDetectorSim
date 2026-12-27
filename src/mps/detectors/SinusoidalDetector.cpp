#include "mps/detectors/SinusoidalDetector.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/RandomGenerator.hpp"
#include <cmath>
#include <cstddef>

namespace mps
{
    auto SinusoidalDetector::y_response(size_t module_idx, double y_real) const -> double
    {
        // TODO: Think again if this makes really sense?? Is presigma really uncertainty of param?
        auto a_val =
            RandomGenerator::sample_normal(get_params_vec_ref(0)[module_idx], get_stddev_vec_ref(0)[module_idx]);
        auto b_val =
            RandomGenerator::sample_normal(get_params_vec_ref(1)[module_idx], get_stddev_vec_ref(1)[module_idx]);

        return a_val * std::sin(b_val * y_real);
    }

    void SinusoidalDetector::get_mille_point(double y_meas,
                                             double y_0,
                                             size_t module_idx,
                                             const LocalDerivatives& loc_derivs_inner,
                                             centipede::EntryPoint<>& entrypoint,
                                             const ModuleValues& initial_params

    ) const
    {
        auto a = initial_params[0];
        auto b = initial_params[1];

        const auto loc_deriv_outer = a * b * std::cos(b * y_0);
        const auto label_base = static_cast<int>(module_idx * get_num_params());
        // FIXME: DRY violation, put formula to centralized function
        const auto y_model = a * sin(b * y_0);
        const auto residue = static_cast<float>(y_meas - y_model);
        entrypoint.reset();

        entrypoint.reserve_locals(2)
            .reserve_globals(2)
            .add_local(loc_derivs_inner[0] * loc_deriv_outer)
            .add_local(loc_derivs_inner[1] * loc_deriv_outer)
            .add_global(label_base + 1, std::sin(b * y_0))
            .add_global(label_base + 2, y_0 * a * std::cos(b * y_0))
            .set_measurement(residue, 0.1F);
    };
} // namespace mps
