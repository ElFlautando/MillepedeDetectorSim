#include "mps/millepede/PedeResParser.hpp"

#include <fstream>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace mps
{
    auto PedeResParser::split_str_view(std::string_view str, char delim) -> std::vector<std::string_view>
    {
        auto splits = std::vector<std::string_view>{};

        for (auto sub_str_begin = str.find_first_not_of(delim); sub_str_begin != std::string_view::npos;
             sub_str_begin = str.find_first_not_of(delim, sub_str_begin))
        {
            auto sub_str_end = str.find_first_of(delim, sub_str_begin);

            // If there is no more delimiter, the end of line got reached
            if (sub_str_end == std::string_view::npos)
            {
                sub_str_end = str.size();
            }

            auto split = str.substr(sub_str_begin, sub_str_end - sub_str_begin);
            splits.push_back(split);
            sub_str_begin = sub_str_end;
        }

        return splits;
    }

    auto PedeResParser::parse_line(const std::vector<std::string_view>& splits) -> PedeResultEntry
    {
        constexpr auto short_line = 3;
        constexpr auto fit_res_line = 4;
        constexpr auto long_line = 5;

        if (splits.size() > long_line || splits.size() < short_line)
        {
            throw std::runtime_error("Reached line that cannot be parsed");
        }

        auto entry = PedeResultEntry{};
        entry.label = std::stoi(std::string{ splits[0] });
        entry.value = std::stof(std::string{ splits[1] });
        entry.pre_simga = std::stof(std::string{ splits[2] });

        if (splits.size() == fit_res_line)
        {
            entry.correction = std::stof(std::string{ splits[3] });
        }

        if (splits.size() > fit_res_line)
        {
            entry.error = std::stof(std::string{ splits[4] });
        }

        return entry;
    }

    auto PedeResParser::parse_result(std::string_view file_path, int skip) -> std::vector<PedeResultEntry>
    {
        auto results = std::vector<PedeResultEntry>{};
        auto infile = std::ifstream(std::string{ file_path });
        auto buffer = std::string{};
        if (infile.is_open())
        {

            for ([[maybe_unused]] auto idx : std::views::iota(0, skip))
            {
                std::getline(infile, buffer);
            }

            while (std::getline(infile, buffer))
            {
                auto splits = split_str_view(buffer, ' ');
                auto line_res = parse_line(splits);
                results.push_back(line_res);
            }
        }
        else
        {
            throw std::runtime_error("Could not open millepede result file.");
        }

        return results;
    }

} // namespace mps
