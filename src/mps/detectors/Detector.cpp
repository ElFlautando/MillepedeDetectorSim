#include "mps/detectors/Detector.hpp"
#include "mps/json/ConfigStructure.hpp"
#include "mps/json/RuntimeStructs.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/RandomGenerator.hpp"

#include <algorithm>
#include <cstddef>
#include <format>
#include <iterator>
#include <ranges>
#include <stdexcept>
#include <utility>
#include <vector>

#ifdef HAS_CLI
#include "mps/detector_utils/DetectorTypes.hpp"
#include <magic_enum/magic_enum.hpp>
#endif

namespace mps
{
    Detector::Detector(const DetectorSpec& spec, size_t num_params)
        : num_modules_{ spec.num_modules }
        , num_params_{ num_params }
#ifdef HAS_CLI
        , detector_type_{ magic_enum::enum_cast<DetectorType>(spec.type).value() }
#endif
    {
    }

#ifdef HAS_CLI
    Detector::Detector(const DetectorSpec& spec, const ParamData& state, size_t num_params)
        : Detector{ spec, num_params }
    {
        params_vec_.reserve(num_modules_);
        stddev_vec_.reserve(num_modules_);
        // TODO : use transform_to_param_module_pair() here from ParamDataIO
        std::ranges::transform(state | std::views::stride(2),
                               std::back_inserter(params_vec_),
                               [](const NamedVariable<ModuleValues>& param_values_per_module)
                               { return param_values_per_module.second; });

        std::ranges::transform(state | std::views::drop(1) | std::views::stride(2),
                               std::back_inserter(stddev_vec_),
                               [](const NamedVariable<ModuleValues>& stddevs_per_module)
                               { return stddevs_per_module.second; });
    };
#endif

    auto Detector::init(const std::vector<NamedVariable<MinMaxPair>>& param_ranges,
                        const std::vector<NamedVariable<double>>& stddevs) -> void
    {
        if (stddevs.size() != get_num_params())
        {
            throw std::invalid_argument(std::format(
                "Number of parameters ({}) and stddev ({}) must be equal. ", get_num_params(), stddevs.size()));
        }

        stddev_vec_.reserve(get_num_params());
        std::ranges::transform(stddevs,
                               std::back_inserter(stddev_vec_),
                               [this](const NamedVariable<double>& named_stddevs)
                               { return ModuleValues(num_modules_, named_stddevs.second); });
        if (param_ranges.size() != get_num_params())
        {
            throw std::runtime_error(
                "List of parameter range for initialization must match number of parameters of this detector");
        }
        params_vec_.resize(num_params_);
        for (const auto& [params, param_range] : std::ranges::views::zip(params_vec_, param_ranges))
        {
            params.clear();
            params.resize(num_modules_);
            auto min_max_range = param_range.second;

            auto get_rnd_param = [&min_max_range]()
            { return RandomGenerator::sample_uniform(min_max_range[0], min_max_range[1]); };
            std::ranges::generate(params, get_rnd_param);
        }
    }

    auto Detector::get_module_position(size_t module_idx) const -> double
    {
        return module_spacing_ * static_cast<double>(module_idx);
    }

    auto Detector::x_response(size_t module_idx) const -> double
    {
        const auto offset = RandomGenerator::sample_uniform(-module_width_ / 2, module_width_ / 2);
        // std::println("!!! Offset {}", offset);
        return get_module_position(module_idx) + offset;

        // return get_module_position(module_idx);
    }

    auto Detector::get_detector_state() const -> ParamData
    {
        return ParamDataIO::transform_to_param_data(params_vec_, stddev_vec_, metadata_.param_names);
    }
} // namespace mps
