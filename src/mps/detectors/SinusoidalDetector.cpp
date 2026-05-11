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
            RandomGenerator::sample_normal(get_params_vec_ref()[0][module_idx], get_stddev_vec_ref()[0][module_idx]);
        auto b_val =
            RandomGenerator::sample_normal(get_params_vec_ref()[1][module_idx], get_stddev_vec_ref()[1][module_idx]);

        return a_val * std::sin(b_val * y_real);
    }

    auto SinusoidalDetector::get_mille_point(const LocalDerivatives& loc_derivs_inner,
                                             size_t idx,
                                             double y_meas,
                                             double y_0,
                                             const ModuleValues& initial_params) const -> MilleDataPoint
    {
        auto a = initial_params[0];
        auto b = initial_params[1];

        const auto loc_deriv_outer = a * b * std::cos(b * y_0);
        const auto loc_derivs = LocalDerivatives{ static_cast<float>(loc_derivs_inner[0] * loc_deriv_outer),
                                                  static_cast<float>(loc_derivs_inner[1] * loc_deriv_outer) };

        const auto label_base = static_cast<int>(idx * get_num_params());
        const auto glob_derivs = GlobalLabeledDerivatives{ { label_base + 1, std::sin(b * y_0) },
                                                           { label_base + 2, y_0 * a * std::cos(b * y_0) } };

        // FIXME: DRY violation, put formula to centralized funciton
        const auto y_model = a * sin(b * y_0);
        const auto residue = static_cast<float>(y_meas - y_model);

        return MilleDataPoint{ .locals = loc_derivs, .globals = glob_derivs, .measurement = residue, .sigma = 0.1F };
    };
} // namespace mps
