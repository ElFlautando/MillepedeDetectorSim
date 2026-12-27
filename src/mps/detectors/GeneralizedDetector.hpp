#pragma once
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
        constexpr auto DETECTOR_TYPE = DetectorType::generalized;
        constexpr auto NUM_PARAMS = 2;
    } // namespace GeneralizedDetDefaults

    class GeneralizedDetector : public Detector
    {
      public:
        // construct detector without prior state
        explicit GeneralizedDetector(const DetectorSpec& spec)

            : Detector{ spec, GeneralizedDetDefaults::NUM_PARAMS }
            , module_width_{ spec.module_width }
        {
        }

        // rebuild detector from state
        explicit GeneralizedDetector(const DetectorSpec& spec, const ParamData& state)
            : Detector{ spec, state, GeneralizedDetDefaults::NUM_PARAMS }
        {
        }

        [[nodiscard]] auto y_response(size_t module_idx, double y_real, const PerParamModuleValue& pars) const
            -> double;

        [[nodiscard]] auto y_response(size_t module_idx, double y_real) const -> double
        {
            return y_response(module_idx, y_real, get_params_vec_ref());
        }

        [[nodiscard]] auto y_response_smeared(size_t module_idx, double y_real) const -> double;
        [[nodiscard]] auto get_transformed_parameters() const -> PerParamModulePair;
        [[nodiscard]] auto get_transformed_parameters(
            std::tuple<const PerParamModuleValue&, const PerParamModuleValue&> params_stddev_pair) const
            -> PerParamModulePair;
        [[nodiscard]] auto get_inverse_transformed_parameters(
            std::tuple<const PerParamModuleValue&, const PerParamModuleValue&> params_stddev_pair) const
            -> PerParamModulePair;

        void get_mille_point(double y_meas,
                             double y_0,
                             size_t module_idx,
                             const LocalDerivatives& loc_derivs_inner,
                             centipede::EntryPoint<>& entrypoint,
                             double sigma = 1.0) const
        {
            get_mille_point(y_meas, y_0, module_idx, loc_derivs_inner, entrypoint, get_params_vec_ref(), sigma);
        }

        void get_mille_point(double y_meas,
                             double y_0,
                             size_t module_idx,
                             const LocalDerivatives& loc_derivs_inner,
                             centipede::EntryPoint<>& entrypoint,
                             const PerParamModuleValue& pars,
                             double sigma = 1.0) const;

        [[nodiscard]] static auto get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) -> double;

      private:
        double module_width_ = 0.;
    };
} // namespace mps
