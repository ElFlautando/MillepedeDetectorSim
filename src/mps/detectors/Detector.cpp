#include "mps/detectors/Detector.hpp"
#include "mps/detector_utils/DetectorTypes.hpp"
#include "mps/json/ConfigStructure.hpp"
#include "mps/json/RuntimeStructs.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/RandomGenerator.hpp"
#include <cstddef>
#include <magic_enum/magic_enum.hpp>
#include <ranges>

namespace mps
{
    Detector::Detector(const DetectorSpec& spec, size_t num_params)
        : num_modules_{ spec.num_modules }
        , num_params_{ num_params }
        , module_meas_std_{ spec.module_meas_std }
        , detector_type_{ magic_enum::enum_cast<DetectorType>(spec.type).value() }
    {
    }

    Detector::Detector(const DetectorSpec& spec, const ParamData& state, size_t num_params)
        : Detector{ spec, num_params }
    {
        params_vec_ = state | std::views::stride(2) | std::ranges::to<PerParamModuleValue>();
        stddev_vec_ = state | std::views::drop(1) | std::views::stride(2) | std::ranges::to<PerParamModuleValue>();
    };

    auto Detector::get_module_position(size_t module_idx) const -> double
    {
        return module_spacing_ * static_cast<double>(module_idx);
    }

    auto Detector::x_response(size_t module_idx) const -> double
    {
        const auto offset = RandomGenerator::sample_uniform(-module_width_ / 2, module_width_ / 2);
        return get_module_position(module_idx) + offset;
    }

} // namespace mps
