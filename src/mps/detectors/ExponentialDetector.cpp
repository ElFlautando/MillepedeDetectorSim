#include "mps/detectors/ExponentialDetector.hpp"
#include "mps/data/MilleData.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/RandomGenerator.hpp"

#include <cmath>
#include <cstddef>

namespace mps
{
    auto ExponentialDetector::y_response(size_t module_idx, double y_real) const -> double
    {
        auto a_val =
            RandomGenerator::sample_normal(get_params_vec_ref()[0][module_idx], get_stddev_vec_ref()[0][module_idx]);
        auto b_val =
            RandomGenerator::sample_normal(get_params_vec_ref()[1][module_idx], get_stddev_vec_ref()[1][module_idx]);

        return a_val * std::exp(b_val * y_real);
    }

    void ExponentialDetector::get_mille_point(const LocalDerivatives& loc_derivs_inner,
                                              MilleDataPoint& entrypoint,
                                              size_t idx,
                                              double y_meas,
                                              double y_0,
                                              const ModuleValues& initial_params) const
    {
        entrypoint.clear();
        auto a = initial_params[0];
        auto b = initial_params[1];

        const auto loc_deriv_outer = a * b * std::exp(b * y_0);
        entrypoint.locals.emplace_back(static_cast<float>(loc_derivs_inner[0] * loc_deriv_outer));
        entrypoint.locals.emplace_back(static_cast<float>(loc_derivs_inner[1] * loc_deriv_outer));

        const auto label_base = static_cast<int>(idx * get_num_params());
        entrypoint.globals.emplace_back(label_base + 1, std::exp(b * y_0));
        entrypoint.globals.emplace_back(label_base + 2, y_0 * a * std::exp(b * y_0));

        // FIXME: DRY violation, put formula to centralized funciton
        const auto y_model = a * std::exp(b * y_0);
        entrypoint.measurement = static_cast<float>(y_meas - y_model);
        entrypoint.sigma = 0.1F;
    }
} // namespace mps
