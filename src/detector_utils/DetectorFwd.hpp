#pragma once

// #include "ExponentialDetector.hpp"
#include "GeneralizedDetector.hpp"
#include "QuadraticDetector.hpp"
#include "SimpleDetector.hpp"
// #include "SinusoidalDetector.hpp"

#include <variant>

// using DetectorVariant =
//     std::variant<SimpleDetector, GeneralizedDetector, SinusoidalDetector, ExponentialDetector, QuadraticDetector>;
//
using DetectorVariant = std::variant<SimpleDetector, GeneralizedDetector, QuadraticDetector>;
