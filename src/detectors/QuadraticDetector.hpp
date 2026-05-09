#pragma once
#include "CommonAlias.hpp"
#include "ConfigStructure.hpp"
#include "Detector.hpp"
#include "DetectorTypes.hpp"
#include "RuntimeStructs.hpp"

#include <cstddef>

namespace QuadraticDetDefaults
{
    constexpr auto DEFAULT_PARAM_STDDEV = 1.0;
    constexpr auto DETECTOR_TYPE = DetectorType::sinusoidal;
    constexpr auto NUM_PARAMS = 3;
} // namespace QuadraticDetDefaults

namespace millepede
{
    struct MilleDataPoint;
}

class QuadraticDetector : public Detector
{
  public:
    // construct detector without prior state
    explicit QuadraticDetector(const DetectorSpec& spec)

        : Detector{ spec, QuadraticDetDefaults::NUM_PARAMS }
    {
    }

    // rebuild detector from state
    explicit QuadraticDetector(const DetectorSpec& spec, const ParamData& state)
        : Detector{ spec, state, QuadraticDetDefaults::NUM_PARAMS }
    {
    }

    [[nodiscard]] auto y_response(size_t module_idx, double y_real) const -> double;

    [[nodiscard]] auto get_mille_point(double y_meas,
                                       double y_0,
                                       size_t module_idx,
                                       const LocalDerivatives& loc_derivs_inner,
                                       double sigma = 1.0) const -> millepede::MilleDataPoint;

    [[nodiscard]] auto get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) const -> double;
};
