#include "SimpleDetector.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/RandomGenerator.hpp"
#include <cstddef>

namespace mps
{
    auto SimpleDetector::y_response(size_t module_idx, double y_real) const -> double
    {
        constexpr auto par_name = par_names[0];
        const auto b_val = RandomGenerator::sample_normal(get_params_vec_ref(par_name)[module_idx],
                                                          get_stddev_vec_ref(par_name)[module_idx]);
        return y_real - b_val;
    }

    void SimpleDetector::get_mille_point(const ModuleData& module_data,
                                         centipede::EntryPoint<>& entrypoint,
                                         [[maybe_unused]] double sigma) const
    {
        entrypoint.reset();
        entrypoint.add_local(module_data.x, module_data.x_err);
        entrypoint.add_local(1.F, 0.F);
        entrypoint.add_global(get_global_idx("b", module_data.module_id), -1.0F);
        entrypoint.set_measurement(module_data.y, module_data.y_err);
    };

    auto SimpleDetector::get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) const -> double
    {
        return y_meas - param_init_vals.at(0);
    }

    // auto SimpleDetector::y_response_smeared(size_t module_idx, double y_real) const -> double
    // {
    //     const auto error =
    //         RandomGenerator::sample_normal(get_params_vec_ref(0)[module_idx], get_stddev_vec_ref(0)[module_idx]);

    //     return y_real + error;
    // }

} // namespace mps
