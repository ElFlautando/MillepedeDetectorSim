#pragma once

#include <cstdint>

namespace mps
{
    class SimpleDetector;
    class GeneralizedDetector;
    class QuadraticDetector;

    enum class DetectorType : std::uint8_t
    {
        simple,
        generalized,
        sinusoidal,
        exponential,
        quadratic,
    };

    template <DetectorType type>
    struct DetectorClassOf
    {
    };

    template <>
    struct DetectorClassOf<DetectorType::simple>
    {
        using type = SimpleDetector;
    };

    template <>
    struct DetectorClassOf<DetectorType::generalized>
    {
        using type = GeneralizedDetector;
    };

    template <>
    struct DetectorClassOf<DetectorType::quadratic>
    {
        using type = QuadraticDetector;
    };

    template <DetectorType type>
    using DetectorTypeClass = DetectorClassOf<type>::type;

} // namespace mps
