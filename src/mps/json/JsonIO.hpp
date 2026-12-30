#pragma once

#include "mps/utils/FileUtils.hpp"
#include <fstream>
#include <string>
#include <string_view>

#include <glaze/core/common.hpp>
#include <glaze/core/context.hpp>
#include <glaze/core/meta.hpp>
#include <glaze/core/opts.hpp>
#include <glaze/core/write.hpp>
#include <glaze/json/write.hpp>

namespace mps
{
    struct DetectorConfig;
    struct DetectorDescription;

    class JsonIO
    {

      public:
        template <typename T>
        [[nodiscard]] static T get_data(std::string_view json_path);

        template <typename T>
        static auto write_file(std::string_view json_path, const T& json) -> void;

        static auto get_to_data(auto& data, const std::string_view json_path) -> std::string
        {
            auto json_str = read_file(json_path);
            auto err = glz::read_json(data, json_str);
            if (err)
            {
                return std::format("{}", glz::format_error(err, json_str));
            }
            return {};
        }

      private:
        [[nodiscard]] static auto read_file(std::string_view json_path) -> std::string;
        static auto print_error(glz::error_ctx err, std::string_view buffer, std::string_view path) -> void;
    };

    // const DetectorDescription& json
    //  T to concept json writable struct
    template <typename T>
    auto JsonIO::write_file(const std::string_view json_path, const T& json) -> void
    {

        auto buffer = std::string{};
        auto err = glz::write<glz::opts{ .prettify = true }>(json, buffer);
        if (err)
        {
            print_error(err, buffer, json_path);
        }
        auto outfile = std::ofstream{ std::string{ json_path } };

        outfile << buffer;
    }

    template <typename T>
    auto JsonIO::get_data(const std::string_view json_path) -> T
    {
        auto json_str = read_file(json_path);
        auto data = T{};
        auto err = glz::read_json(data, json_str);
        if (err)
        {
            print_error(err, json_str, json_path);
        }
        return data;
    }
} // namespace mps
