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
    namespace ExponentialDetDefaults
    {
        constexpr auto DEFAULT_PARAM_STDDEV = 1.0;
        constexpr auto DETECTOR_TYPE = DetectorType::exponential;
        constexpr auto NUM_PARAMS = 2;
    } // namespace ExponentialDetDefaults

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
        void get_mille_point(const LocalDerivatives& loc_derivs_inner,
                             centipede::EntryPoint<>& entrypoint,
                             size_t idx,
                             double y_meas,
                             double y_0,
                             const ModuleValues& initial_params) const;
    };
} // namespace mps
