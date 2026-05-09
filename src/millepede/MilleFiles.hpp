#pragma once

#include <fmt/format.h>
#include <string>
#include <string_view>

namespace MilleFiles
{
    constexpr auto root_file_base = std::string_view{ ".root" };
    constexpr auto mille_file_base = std::string_view{ "mille.bin" };
    constexpr auto steer_file_base = std::string_view{ "steer.txt" };
    constexpr auto params_file_base = std::string_view{ "params.txt" };

    struct MilleFiles
    {
        std::string root_file;
        std::string mille_file;
        std::string steer_file;
        std::string parameters_file;
    };

    [[nodiscard]] inline MilleFiles get_mille_files(std::string_view name)
    {
        return { .root_file = { fmt::format("{}{}", name, root_file_base) },
                 .mille_file = { fmt::format("{}_{}", name, mille_file_base) },
                 .steer_file = { fmt::format("{}_{}", name, steer_file_base) },
                 .parameters_file = { fmt::format("{}_{}", name, params_file_base) } };
    }

} // namespace MilleFiles
