#pragma once
#include "mps/data/EventData.hpp"
#include "mps/detector_utils/DetectorTypes.hpp"
#include "mps/detectors/Detector.hpp"
#include "mps/json/ConfigStructure.hpp"
#include "mps/json/RuntimeStructs.hpp"
#include "mps/utils/CommonAlias.hpp"
#include <centipede/centipede.hpp>
#include <cstddef>

namespace mps
{
    namespace GeneralizedDetDefaults
    {
        constexpr auto DEFAULT_PARAM_STDDEV = 1.0;
        constexpr auto DETECTOR_TYPE = DetectorType::linear;
        constexpr auto NUM_PARAMS = 2;
    } // namespace GeneralizedDetDefaults

    /**
     * @brief Linear detector model
     *
     * y = mx + c
     * y = a y' + b
     * Calibration equation:
     * 0 = a y' + b - mx - c
     */

    // TODO: Parameter names should be fixed for each modules
    class LinearDetector : public Detector
    {
      public:
        static constexpr std::array<std::string_view, 2> par_names{ "a", "b" };
        // construct detector without prior state
        explicit LinearDetector(const DetectorSpec& spec)

            : Detector{ spec, GeneralizedDetDefaults::NUM_PARAMS }
        {
        }

        // rebuild detector from state
        explicit LinearDetector(const DetectorSpec& spec, const ParamData& state)
            : Detector{ spec, state, GeneralizedDetDefaults::NUM_PARAMS }
        {
        }

        // [[nodiscard]] auto y_response(size_t module_idx, double y_real, const PerParamModuleValue& pars) const
        // -> double;

        [[nodiscard]] auto y_response(size_t module_idx, double y_real) const -> double;
        // {
        //     return y_response(module_idx, y_real, get_params_vec_ref());
        // }

        // [[nodiscard]] auto y_response_smeared(size_t module_idx, double y_real) const -> double;
        [[nodiscard]] auto get_transformed_parameters() const -> PerParamModulePair;
        [[nodiscard]] auto get_transformed_parameters(
            std::tuple<const PerParamModuleValue&, const PerParamModuleValue&> params_stddev_pair) const
            -> PerParamModulePair;
        [[nodiscard]] auto get_inverse_transformed_parameters(
            std::tuple<const PerParamModuleValue&, const PerParamModuleValue&> params_stddev_pair) const
            -> PerParamModulePair;

        void get_mille_point(const ModuleData& module_data,
                             centipede::EntryPoint<>& entrypoint,
                             double sigma = 1.0) const;

        [[nodiscard]] static auto get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) -> double;

        [[nodiscard]] auto get_global_idx(std::string_view par_name, std::size_t module_id) const -> std::size_t;
    };
} // namespace mps
