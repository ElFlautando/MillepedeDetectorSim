#pragma once

#include <Rtypes.h>
#include <format>
#include <vector>

namespace mps
{
    struct Data
    {
        double theta{};
        double offset{};
        std::vector<double> x;
        std::vector<double> y;
        std::vector<double> module_id;

        Data() = default;

        auto size() const -> auto
        {
            return module_id.size();
        }

        ClassDefNV(Data, 1);
    };

} // namespace mps

#ifndef __ROOTCLING__
template <>
struct std::formatter<mps::Data>
{
    static constexpr auto parse(std::format_parse_context& ctx)
    {
        return ctx.begin();
    }

    static constexpr auto format(const mps::Data& data, std::format_context& ctn)
    {
        return std::format_to(ctn.out(),
                              "theta: {} \n offset: {}\n x: {}\n y: {} \n module_id: {}",
                              data.theta,
                              data.offset,
                              data.x,
                              data.y,
                              data.module_id

        );
    }
};
#endif
