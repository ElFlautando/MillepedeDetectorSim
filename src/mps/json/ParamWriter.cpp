#include "mps/json/ParamWriter.hpp"
#include "mps/json/JsonIO.hpp"
#include "mps/utils/CommonAlias.hpp"

#include <string>
#include <string_view>
#include <vector>

namespace mps
{
    void ParamWriter::append_data(std::string_view data_name, const std::vector<NamedVariable<ModuleValues>>& data)
    {
        data_.data.insert_or_assign(std::string{ data_name }, data);
    }

    void ParamWriter::write(std::string_view file_path) const { JsonIO::write_file(file_path, data_); }
} // namespace mps
