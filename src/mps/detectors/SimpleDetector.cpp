#include "SimpleDetector.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/RandomGenerator.hpp"
#include <cstddef>

namespace mps
{
    auto SimpleDetector::y_response(size_t module_idx, double y_real) const -> double
    {
        auto b_val = get_params_vec_ref(0)[module_idx];
        return y_real + b_val;
    }

    void SimpleDetector::get_mille_point(const ModuleData& module_data,
                                         centipede::EntryPoint<>& entrypoint,
                                         [[maybe_unused]] double sigma) const
    {
        entrypoint.reset();
        entrypoint.set_locals(module_data.x, 1.F);
        auto label_base = static_cast<int>(module_data.module_id * get_num_params());
        entrypoint.add_global(label_base + 1, 1.0F);

        entrypoint.set_measurement(centipede::ValueErrorF{ static_cast<float>(module_data.y), 0.1F });
    };

    auto SimpleDetector::get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) const -> double
    {
        return y_meas - param_init_vals.at(0);
    }

    auto SimpleDetector::y_response_smeared(size_t module_idx, double y_real) const -> double
    {
        const auto b_val =
            RandomGenerator::sample_normal(get_params_vec_ref(0)[module_idx], get_stddev_vec_ref(0)[module_idx]);

        return y_real + b_val;
    }

} // namespace mps
