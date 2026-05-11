#pragma once

// #include "ExponentialDetector.hpp"
#include "mps/detectors/GeneralizedDetector.hpp"
#include "mps/detectors/QuadraticDetector.hpp"
#include "mps/detectors/SimpleDetector.hpp"
// #include "mps/detectors/SinusoidalDetector.hpp"

#include <variant>

// using DetectorVariant =
//     std::variant<SimpleDetector, GeneralizedDetector, SinusoidalDetector, ExponentialDetector, QuadraticDetector>;
//
namespace mps
{
    using DetectorVariant = std::variant<SimpleDetector, GeneralizedDetector, QuadraticDetector>;
}
