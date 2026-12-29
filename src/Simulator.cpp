#include "CLI/CLI.hpp"
#include "SimulatorEngine.hpp"
#include <centipede/centipede.hpp>
#include <cstdlib>
#include <format>
#include <magic_enum/magic_enum.hpp>
#include <mps/MPS.hpp>
#include <mps/detector_utils/DetectorTypes.hpp>
#include <mps/utils/CommonAlias.hpp>
#include <spdlog/common.h>
#include <spdlog/spdlog.h>
#include <string_view>
#include <vector>

constexpr auto par_filename = std::string_view{ "pars.json" };

constexpr auto output_data_filename = std::string_view{ "mille_data" };

auto main(int argc, char** argv) -> int
{

    auto app = CLI::App{ "Generating simulated data using MPS" };
    auto n_events = 1000UZ;
    auto log_level_str = std::string{ "info" };
    auto output_format_str = std::string{ "proto" };

    app.add_option("-n, --n-events", n_events, "Set the number of events")->capture_default_str();

    app.add_option("-l,--log",
                   log_level_str,
                   std::format("Set the log level among: {}", magic_enum::enum_names<spdlog::level::level_enum>()));

    app.add_option("--output-format",
                   output_format_str,
                   std::format("Set the output format: {}", magic_enum::enum_names<centipede::common::IO>()));

    CLI11_PARSE(app, argc, argv);

    const auto log_level = magic_enum::enum_cast<spdlog::level::level_enum>(log_level_str);
    const auto output_format = magic_enum::enum_cast<centipede::common::IO>(output_format_str).value();

    if (not log_level)
    {
        spdlog::critical("Unrecognized log level string: {:?}!", log_level_str);
    }
    spdlog::set_level(*log_level);

    auto config = mps::MPSConfig{};
    config.detector.init_sigma = 0.1;
    config.detector.spec.stddevs["a"] = 0.;
    config.detector.spec.stddevs["b"] = 0.;
    config.detector.spec.module_spacing = 0.05;
    config.detector.spec.module_width = 0.02;
    config.detector.spec.parameter_ranges["a"] = MinMaxPair{ .min = 0.9, .max = 1.9 };
    config.detector.spec.parameter_ranges["b"] = MinMaxPair{ .min = 1., .max = 1.5 };
    config.detector.spec.stddevs["a"] = 0.0;
    config.detector.spec.stddevs["b"] = 0.0;
    // config.detector.mille_config.fixed_parameters.at("a") = std::vector{ 0uz, 20uz };
    // config.detector.mille_config.fixed_parameters.at("b") = std::vector<std::size_t>{ 0uz, 20uz };
    config.detector.mille_config.fixed_parameters = {
        { "a", std::vector{ 0UZ, 20UZ } },
        { "b", std::vector{ 0UZ, 20UZ } },
    };

    auto mps = mps::MPS<mps::DetectorType::generalized>{ config };
    mps.init();

    auto generator = centipede::test::Generator{ {
                                                     .output_format = output_format,
                                                     .par_filename = par_filename,
                                                     .output_data_filename = output_data_filename,
                                                     .n_events = n_events,
                                                 },
                                                 config };

    [[maybe_unused]] auto is_ok = generator.init(mps);

    generator.generate(mps, config);

    return EXIT_SUCCESS;
}
