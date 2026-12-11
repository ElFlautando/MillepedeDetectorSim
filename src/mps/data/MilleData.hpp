#pragma once

#ifdef HAS_MILLEPEDE
#include <MilleEntry.hpp>
#else
#include <format>
#include <vector>
#endif

namespace mps
{
#ifndef HAS_MILLEPEDE
    struct MilleEntryPoint
    {
        std::vector<float> locals{};                      // local derivatives
        std::vector<float> local_errs{};                  // local derivatives error
        std::vector<std::pair<int, float>> globals{};     // global label and derivatives pair
        std::vector<std::pair<int, float>> global_errs{}; // global label and error pair
        float measurement = 0.;                           // measurement corresponding to the error value
        float sigma = 1.;                                 // error value
        void clear()
        {
            locals.clear();
            globals.clear();
            local_errs.clear();
            globals.clear();
            global_errs.clear();
            measurement = 0.;
            sigma = 1.;
        }
    };
    using MilleDataPoint = MilleEntryPoint;
#else
    using MilleEntryPoint = millepede::MilleDataPoint;
    using MilleDataPoint = millepede::MilleDataPoint;
#endif
} // namespace mps

#ifndef HAS_MILLEPEDE
template <>
struct std::formatter<mps::MilleEntryPoint>
{
    static constexpr auto parse(std::format_parse_context& ctx)
    {
        return ctx.begin();
    }

    static constexpr auto format(const mps::MilleEntryPoint& point, std::format_context& ctn)
    {
        return std::format_to(ctn.out(),
                              "measurement: {}, sigma: {}\nlocals: {}\nglobals: {}",
                              point.measurement,
                              point.sigma,
                              point.locals,
                              point.globals);
    }
};
#endif
