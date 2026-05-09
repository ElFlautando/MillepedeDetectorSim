#pragma once

#include "CommonAlias.hpp"
#include "RuntimeStructs.hpp"

#include <string_view>
#include <vector>

class ParamWriter
{
  public:
    ParamWriter() = default;
    void append_data(std::string_view data_name, const std::vector<NamedVariable<ModuleValues>>& data);
    void write(std::string_view file_path) const;

  private:
    ParamDataCollection data_;
};
