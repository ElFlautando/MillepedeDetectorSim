#pragma once
#include "CommonAlias.hpp"
#include "ConfigStructure.hpp"
#include "Detector.hpp"
#include "DetectorTypes.hpp"
#include "RuntimeStructs.hpp"

#include <cstddef>

namespace ExponentialDetDefaults
{
    constexpr auto DEFAULT_PARAM_STDDEV = 1.0;
    constexpr auto DETECTOR_TYPE = DetectorType::exponential;
    constexpr auto NUM_PARAMS = 2;
} // namespace ExponentialDetDefaults

namespace millepede
{
    struct MilleDataPoint;
}

class ExponentialDetector : public Detector
{
  public:
    // construct detector without prior state
    explicit ExponentialDetector(const DetectorSpec& spec)

        : Detector{ spec, ExponentialDetDefaults::NUM_PARAMS }
    {
    }

    // rebuild detector from state
    explicit ExponentialDetector(const DetectorSpec& spec, const ParamData& state)
        : Detector{ spec, state, ExponentialDetDefaults::NUM_PARAMS }
    {
    }

    [[nodiscard]] auto y_response(size_t module_idx, double y_real) const -> double;
    [[nodiscard]] auto get_mille_point(const LocalDerivatives& loc_derivs_inner,
                                       size_t idx,
                                       double y_meas,
                                       double y_0,
                                       const ModuleValues& initial_params) const -> millepede::MilleDataPoint;
};
