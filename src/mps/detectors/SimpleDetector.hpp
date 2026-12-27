#pragma once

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

    class SimpleDetector : public Detector
    {
      public:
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
        [[nodiscard]] auto y_response_smeared(size_t module_idx, double y_real) const -> double;

        void get_mille_point(double y_meas,
                             double y_0,
                             size_t module_idx,
                             const LocalDerivatives& loc_derivs_inner,
                             centipede::EntryPoint<>& entrypoint,
                             double sigma = 1.0) const;

        [[nodiscard]] auto get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) const -> double;
    };
} // namespace mps
