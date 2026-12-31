#pragma once

#include "mps/data/EventData.hpp"
#include "mps/detector_utils/DetectorTypes.hpp"
#include "mps/detectors/Detector.hpp"
#include "mps/json/ConfigStructure.hpp"
#include "mps/json/RuntimeStructs.hpp"
#include "mps/utils/CommonAlias.hpp"
#include <centipede/centipede.hpp>

#include <cstddef>

namespace millepede
{
    struct MilleDataPoint;
}

namespace mps
{
    namespace SimpleDetDefaults
    {
        constexpr auto DEFAULT_PARAM_STDDEV = 1.0;
        constexpr auto DETECTOR_TYPE = DetectorType::simple;
        constexpr auto NUM_PARAMS = 1;
    } // namespace SimpleDetDefaults

    /**
     * @brief Simple detector
     *
     * Equation:
     * y = y' + b
     * y = mx + c
     *
     * calibration equation
     * y' = mx + c - b
     * global parameters: b
     * local parameters: mc
     * @see ref
     */
    class SimpleDetector : public Detector
    {
      public:
        static constexpr std::array<std::string_view, 1> par_names{ "b" };
        SimpleDetector() = default;

        explicit SimpleDetector(const DetectorSpec& spec)
            : Detector{ spec, SimpleDetDefaults::NUM_PARAMS }
        {
        }

        explicit SimpleDetector(const DetectorSpec& spec, const ParamData& state)
            : Detector{ spec, state, SimpleDetDefaults::NUM_PARAMS }
        {
        }

        [[nodiscard]] auto y_response(size_t module_idx, double y_real) const -> double;
        // [[nodiscard]] auto y_response_smeared(size_t module_idx, double y_real) const -> double;

        void get_mille_point(const ModuleData& module_data,
                             centipede::EntryPoint<>& entrypoint,
                             double sigma = 1.0) const;

        static auto get_global_idx(std::string_view /*par_name*/, std::size_t module_id) -> std::size_t
        {
            return module_id;
        }

        [[nodiscard]] auto get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) const -> double;

        [[nodiscard]] static auto get_transformed_parameters(
            std::tuple<const PerParamModuleValue&, const PerParamModuleValue&> params_stddev_pair) -> PerParamModulePair
        {
            constexpr auto par_name = par_names[0];
            auto transformed_par =
                PerParamModuleValue{ { par_name,
                                       std::get<0>(params_stddev_pair).at(par_name) |
                                           std::views::transform([](const auto value) -> auto { return -value; }) |
                                           std::ranges::to<ModuleValues>() } };
            auto transformed_par_err =
                PerParamModuleValue{ { par_name, std::get<1>(params_stddev_pair).at(par_name) } };
            return std::pair{ transformed_par, transformed_par_err };
        }
    };
} // namespace mps
