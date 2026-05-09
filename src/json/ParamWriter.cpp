#include "ParamWriter.hpp"
#include "CommonAlias.hpp"
#include "JsonIO.hpp"

#include <string>
#include <string_view>
#include <vector>

void ParamWriter::append_data(std::string_view data_name, const std::vector<NamedVariable<ModuleValues>>& data)
{
    data_.data.insert_or_assign(std::string{ data_name }, data);
}

void ParamWriter::write(std::string_view file_path) const { JsonIO::write_file(file_path, data_); }
