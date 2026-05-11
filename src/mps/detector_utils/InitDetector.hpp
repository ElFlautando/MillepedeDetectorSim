#pragma once

#include "mps/detector_utils/DetectorFwd.hpp"
#include "mps/detector_utils/DetectorTypes.hpp"
#include "mps/json/ConfigStructure.hpp"
// #include "ExponentialDetector.hpp"
#include "mps/detectors/GeneralizedDetector.hpp"
#include "mps/detectors/QuadraticDetector.hpp"
#include "mps/detectors/SimpleDetector.hpp"
#include "mps/json/RuntimeStructs.hpp"
// #include "mps/detectors/SinusoidalDetector.hpp"
#include <stdexcept>

namespace mps
{
    namespace DetectorFactory
    {
        inline auto make_detector(DetectorType type, const DetectorSpec& spec) -> DetectorVariant
        {
            switch (type)
            {
                case DetectorType::simple:
                    return DetectorVariant{ SimpleDetector{ spec } };
                case DetectorType::generalized:
                    return GeneralizedDetector{ spec };
                case DetectorType::sinusoidal:
                    [[fallthrough]];
                    // return SinusoidalDetector{ spec };
                case DetectorType::exponential:
                    [[fallthrough]];
                    // return ExponentialDetector{ spec };
                case DetectorType::quadratic:
                    return QuadraticDetector{ spec };
            }
            throw std::runtime_error("Invalid detector type.");
        }

        inline auto make_detector(DetectorType type, const DetectorSpec& spec, const ParamData& state)
            -> DetectorVariant
        {
            switch (type)
            {
                case DetectorType::simple:
                    return DetectorVariant{ SimpleDetector{ spec, state } };
                case DetectorType::generalized:
                    return GeneralizedDetector{ spec, state };
                case DetectorType::sinusoidal:
                    [[fallthrough]];
                    // return SinusoidalDetector{ spec, state };
                case DetectorType::exponential:
                    [[fallthrough]];
                    // return ExponentialDetector{ spec, state };
                case DetectorType::quadratic:
                    return QuadraticDetector{ spec, state };
            }
            throw std::runtime_error("Invalid detector type.");
        }
    } // namespace DetectorFactory
} // namespace mps
