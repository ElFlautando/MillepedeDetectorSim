#include "mps/json/JsonIO.hpp"
#include <fmt/format.h>
#include <format>
#include <fstream>
#include <glaze/core/context.hpp>
#include <glaze/core/opts.hpp>
#include <glaze/core/reflect.hpp>
#include <glaze/core/write.hpp>
#include <glaze/json/read.hpp>
#include <glaze/json/write.hpp>
#include <iterator>
#include <stdexcept>
#include <string>
#include <string_view>

namespace mps
{
    auto JsonIO::read_file(const std::string_view json_path) -> std::string
    {
        auto infile = std::ifstream{ std::string{ json_path } };
        auto data = std::string{ std::istreambuf_iterator<char>(infile), std::istreambuf_iterator<char>() };
        return data;
    }

    void JsonIO::print_error(glz::error_ctx err, std::string_view buffer, std::string_view path)
    {
        auto msg = std::format("glz error: {}. Path: {} ", glz::format_error(err, buffer), path);
        throw std::runtime_error(msg);
    }
} // namespace mps
