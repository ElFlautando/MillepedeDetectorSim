#pragma once

#include "mps/detector_utils/DetectorFwd.hpp"
#include "mps/detector_utils/DetectorTypes.hpp"
#include "mps/json/ConfigStructure.hpp"
#include "mps/detectors/GeneralizedDetector.hpp"
#include "mps/detectors/SimpleDetector.hpp"
#include "mps/json/RuntimeStructs.hpp"
#include <stdexcept>

namespace mps::DetectorFactory
{
    inline auto make_detector(DetectorType type, const DetectorSpec& spec) -> DetectorVariant
    {
        switch (type)
        {
            case DetectorType::simple:
                return DetectorVariant{ SimpleDetector{ spec } };
            case DetectorType::linear:
                return LinearDetector{ spec };
            case DetectorType::sinusoidal:
                [[fallthrough]];
                // return SinusoidalDetector{ spec };
            case DetectorType::exponential:
                [[fallthrough]];
                // return ExponentialDetector{ spec };
            case DetectorType::quadratic:
                // return QuadraticDetector{ spec };
            default:
                return LinearDetector{ spec };
        }
        throw std::runtime_error("Invalid detector type.");
    }

    inline auto make_detector(DetectorType type, const DetectorSpec& spec, const ParamData& state) -> DetectorVariant
    {
        switch (type)
        {
            case DetectorType::simple:
                return SimpleDetector{ spec, state };
            case DetectorType::linear:
                return LinearDetector{ spec, state };
            case DetectorType::sinusoidal:
                [[fallthrough]];
                // return SinusoidalDetector{ spec, state };
            case DetectorType::exponential:
                [[fallthrough]];
                // return ExponentialDetector{ spec, state };
            case DetectorType::quadratic:
                // return QuadraticDetector{ spec, state };
            default:
                return LinearDetector{ spec, state };
        }
        throw std::runtime_error("Invalid detector type.");
    }
} // namespace mps::DetectorFactory
