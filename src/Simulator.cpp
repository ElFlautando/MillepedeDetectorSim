#include "CLI/CLI.hpp"
#include "SimulatorEngine.hpp"
#include "mps/MPS.hpp"
#include "mps/detector_utils/DetectorTypes.hpp"
#include "mps/detector_utils/InitDetector.hpp"
#include "mps/json/JsonIO.hpp"
#include "mps/utils/CommonAlias.hpp"
#include <centipede/centipede.hpp>
#include <cstdlib>
#include <format>
#include <magic_enum/magic_enum.hpp>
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
    auto config_path = std::string{ "conf.json" };

    auto dump_config_callback = [&config_path](const std::string& filename) { config_path = filename; };

    app.add_option("-n, --n-events", n_events, "Set the number of events")->capture_default_str();

    app.add_option("-l,--log",
                   log_level_str,
                   std::format("Set the log level among: {}", magic_enum::enum_names<spdlog::level::level_enum>()));

    app.add_option("--output-format",
                   output_format_str,
                   std::format("Set the output format: {}", magic_enum::enum_names<mps::FileType>()));
    app.add_option(
           "-c , --config", config_path, "Set path for config file. If it does not exist an example will be generated")
        ->capture_default_str();

    auto* opt_create_default = app.add_option_function<std::string>(
                                      "--dump-config", dump_config_callback, "Dump default configuration to the file")
                                   ->default_val(config_path)
                                   ->run_callback_for_default()
                                   ->expected(0, 1);

    CLI11_PARSE(app, argc, argv);

    const auto log_level = magic_enum::enum_cast<spdlog::level::level_enum>(log_level_str);
    const auto output_format = magic_enum::enum_cast<mps::FileType>(output_format_str).value();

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

    if (opt_create_default->count() > 0)
    {
        spdlog::info("Creating default configuration file: {}", config_path);
        mps::JsonIO::write_file(config_path, config);
        return EXIT_SUCCESS;
    }

    if (not std::filesystem::exists(config_path))
    {
        spdlog::critical("Config file {:?} does not exist!", config_path);
    }

    auto err_str = mps::JsonIO::get_to_data(config, config_path);
    if (not err_str.empty())
    {
        spdlog::critical("Error occurred when parsing config file {:?}: {}", config_path, err_str);
        return EXIT_FAILURE;
    }

    auto detector_type_str = config.detector.spec.type;

    auto detector_type = magic_enum::enum_cast<mps::DetectorType>(detector_type_str);

    if (not detector_type)
    {
        spdlog::critical("Unrecognized detector model: {}", detector_type_str);
        return EXIT_FAILURE;
    }

    auto detector = mps::DetectorFactory::make_detector(*detector_type, config.detector.spec);

    try
    {
        detector.visit(
            [&config, &output_format, n_events](auto& det) -> void
            {
                auto mps = mps::MPS{ config, det };
                mps.init();

                auto generator = mps::Generator{ {
                                                     .output_format = output_format,
                                                     .par_filename = par_filename,
                                                     .output_data_filename = output_data_filename,
                                                     .n_events = config.generation.num_events,
                                                     .n_par_names = det.get_param_names().size(),
                                                 },
                                                 config };

                [[maybe_unused]] auto is_ok = generator.init(mps);

                generator.generate(mps, config);
            });
    }
    catch (const std::exception& ex)
    {
        spdlog::critical("Exception occurred: {}", ex.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
