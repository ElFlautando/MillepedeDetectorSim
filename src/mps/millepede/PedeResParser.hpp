#pragma once

#include "mps/json/RuntimeStructs.hpp"

#include <string_view>
#include <vector>

struct PedeResult;
struct PedeResultEntry;

namespace mps
{
    class PedeResParser
    {
      public:
        PedeResParser() = default;
        auto parse_result(std::string_view file_path, int skip) -> std::vector<PedeResultEntry>;

      private:
        auto split_str_view(std::string_view str, char delim) -> std::vector<std::string_view>;
        auto parse_line(const std::vector<std::string_view>& splits) -> PedeResultEntry;

    }; // namespace PedeResIO

} // namespace mps
