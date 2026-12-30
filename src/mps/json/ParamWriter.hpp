#pragma once

#include "mps/json/RuntimeStructs.hpp"
#include <string_view>

namespace mps
{
    class ParamWriter
    {
      public:
        ParamWriter() = default;
        void append_data(std::string_view data_name, const ParamData& data);
        void write(std::string_view file_path) const;

      private:
        ParamDataCollection data_;
    };
} // namespace mps
