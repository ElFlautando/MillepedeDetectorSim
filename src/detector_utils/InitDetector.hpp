#pragma once

#include "ConfigStructure.hpp"
#include "DetectorFwd.hpp"
#include "DetectorTypes.hpp"
// #include "ExponentialDetector.hpp"
#include "GeneralizedDetector.hpp"
#include "QuadraticDetector.hpp"
#include "RuntimeStructs.hpp"
#include "SimpleDetector.hpp"
// #include "SinusoidalDetector.hpp"
#include <stdexcept>

namespace DetectorFactory
{
    auto make_detector(DetectorType type, const DetectorSpec& spec) -> DetectorVariant;
    auto make_detector(DetectorType type, const DetectorSpec& spec, const ParamData& state) -> DetectorVariant;
} // namespace DetectorFactory

auto DetectorFactory::make_detector(DetectorType type, const DetectorSpec& spec) -> DetectorVariant
{
    switch (type)
    {
        case DetectorType::simple:
            return DetectorVariant{ SimpleDetector{ spec } };
        case DetectorType::generalized:
            return GeneralizedDetector{ spec };
        // case DetectorType::sinusoidal:
        //     return SinusoidalDetector{ spec };
        // case DetectorType::exponential:
        //     return ExponentialDetector{ spec };
        case DetectorType::quadratic:
            return QuadraticDetector{ spec };
    }
    throw std::runtime_error("Invalid detector type.");
}

auto DetectorFactory::make_detector(DetectorType type, const DetectorSpec& spec, const ParamData& state)
    -> DetectorVariant
{
    switch (type)
    {
        case DetectorType::simple:
            return DetectorVariant{ SimpleDetector{ spec, state } };
        case DetectorType::generalized:
            return GeneralizedDetector{ spec, state };
        // case DetectorType::sinusoidal:
        //     return SinusoidalDetector{ spec, state };
        // case DetectorType::exponential:
        //     return ExponentialDetector{ spec, state };
        case DetectorType::quadratic:
            return QuadraticDetector{ spec, state };
    }
    throw std::runtime_error("Invalid detector type.");
}
