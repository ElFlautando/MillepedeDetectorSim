#pragma once

#include <cstdint>

enum class DetectorType : std::uint8_t
{
    simple,
    generalized,
    sinusoidal,
    exponential,
    quadratic,
};
