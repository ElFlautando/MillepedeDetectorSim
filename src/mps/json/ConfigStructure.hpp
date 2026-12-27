#pragma once

#include "mps/utils/CommonAlias.hpp"
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace mps
{
    enum class FileType : std::uint8_t
    {
        none,
        binary,
        proto,
    };

    namespace ConfigConstants
    {
        constexpr auto ARCHIVED_CONFIG_NAME = std::string_view{ "config.json" };
    }

    struct DetectorSpec
    {
        std::string type{ "generalized" };
        size_t num_modules = 21;
        double module_spacing = 0.05;
        double module_width = 0.0;
        double module_height = 2.5;
        std::vector<std::string> parameter_names{ "a", "b" };
        std::map<std::string, MinMaxPair> parameter_ranges{ { "a", { 0.95, 1.05 } }, { "b", { -0.02, 0.02 } } };
        std::map<std::string, double> stddevs{ { "a", 0.005 }, { "b", 0.005 } };
    };

    struct MilleConfig
    {
        std::map<std::string, std::vector<size_t>> fixed_parameters{ { "a", std::vector<std::size_t>{ 0 } },
                                                                     { "b", std::vector<std::size_t>{ 0, 20 } } };
        bool force_zero_init_vals = false;
        int iterations = 3;
        int min_hit_filter = 3;
        float convergence_limit{ 0.01F };
        std::string pede_method{ "inversion" };
    };

    struct DetectorConfig
    {
        bool enabled{ true };
        std::string name{ "gen0" };
        DetectorSpec spec{};
        std::string param_overwrite_path;
        double init_sigma = 0.01;
        MilleConfig mille_config{};
    };

    struct GenerationConfig
    {
        int num_events{ 10000 };
        double distribution_mix = 0.8;
    };

    struct Config
    {
        GenerationConfig generation{};
        std::string data_root_dir{ "." };
        FileType output_file_type = FileType::binary;
        bool use_date_naming{ true };
        std::vector<DetectorConfig> detectors{ DetectorConfig{} };
        bool debug_mode{ false };
    };
} // namespace mps
