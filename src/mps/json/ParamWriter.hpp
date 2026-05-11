#pragma once

#include "mps/json/RuntimeStructs.hpp"
#include "mps/utils/CommonAlias.hpp"

#include <string_view>
#include <vector>

namespace mps
{
    class ParamWriter
    {
      public:
        ParamWriter() = default;
        void append_data(std::string_view data_name, const std::vector<NamedVariable<ModuleValues>>& data);
        void write(std::string_view file_path) const;

      private:
        ParamDataCollection data_;
    };
} // namespace mps
