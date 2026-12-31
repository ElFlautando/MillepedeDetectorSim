#pragma once

#include <Rtypes.h>
#include <format>
#include <ranges>
#include <vector>

namespace mps
{
    struct ModuleData
    {
        double x{};
        double y{};
        double x_err{};
        double y_err{};
        std::size_t module_id{};
        ClassDefNV(ModuleData, 1);
    };
    struct Data
    {
        double theta{};
        double offset{};
        std::vector<ModuleData> points;

        Data() = default;

        [[nodiscard]] auto size() const -> auto
        {
            return points.size();
        }

        ClassDefNV(Data, 1);
    };

} // namespace mps

#ifndef __ROOTCLING__
template <>
struct std::formatter<mps::ModuleData>
{
    static constexpr auto parse(std::format_parse_context& ctx)
    {
        return ctx.begin();
    }

    static constexpr auto format(const mps::ModuleData& event, std::format_context& ctn)
    {
        return std::format_to(ctn.out(), "x: {}\n y: {} \n module_id: {}", event.x, event.y, event.module_id);
    }
};

template <>
struct std::formatter<mps::Data>
{
    static constexpr auto parse(std::format_parse_context& ctx)
    {
        return ctx.begin();
    }

    static constexpr auto format(const mps::Data& data, std::format_context& ctn)
    {
        return std::format_to(
            ctn.out(),
            "theta: {} \n offset: {}\n Event: {}",
            data.theta,
            data.offset,
            data.points |
                std::views::transform([](const auto& event) -> std::string { return std::format("{}", event); }) |
                std::views::join_with(std::string_view{ "\n" }));
    }
};
#endif
