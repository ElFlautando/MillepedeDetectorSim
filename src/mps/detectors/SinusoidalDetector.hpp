#pragma once
#include "mps/data/MilleData.hpp"
#include "mps/detector_utils/DetectorTypes.hpp"
#include "mps/detectors/Detector.hpp"
#include "mps/json/ConfigStructure.hpp"
#include "mps/json/RuntimeStructs.hpp"
#include "mps/utils/CommonAlias.hpp"
#include <cstddef>

namespace millepede
{
    struct MilleDataPoint;
}

namespace mps
{
    namespace SinusoidalDetDefaults
    {
        constexpr auto DEFAULT_PARAM_STDDEV = 1.0;
        constexpr auto DETECTOR_TYPE = DetectorType::sinusoidal;
        constexpr auto NUM_PARAMS = 2;
    } // namespace SinusoidalDetDefaults

    class SinusoidalDetector : public Detector
    {
      public:
        // construct detector without prior state
        explicit SinusoidalDetector(const DetectorSpec& spec)

            : Detector{ spec, SinusoidalDetDefaults::NUM_PARAMS }
        {
        }

        // rebuild detector from state
        explicit SinusoidalDetector(const DetectorSpec& spec, const ParamData& state)
            : Detector{ spec, state, SinusoidalDetDefaults::NUM_PARAMS }
        {
        }

        [[nodiscard]] auto y_response(size_t module_idx, double y_real) const -> double;
        [[nodiscard]] auto get_mille_point(const LocalDerivatives& loc_derivs_inner,
                                           size_t idx,
                                           double y_meas,
                                           double y_0,
                                           const ModuleValues& initial_params) const -> MilleDataPoint;
    };
} // namespace mps
