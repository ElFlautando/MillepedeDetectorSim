#include "CLI/CLI.hpp"
#include "ConfigStructure.hpp"
#include "DataWriter.hpp"
#include "Detector.hpp"
#include "DetectorConcept.hpp"
#include "DetectorUtils.hpp"
#include "EventGenerator.hpp"
#include "FileUtils.hpp"
#include "InitDetector.hpp"
#include "InitParamGenerator.hpp"
#include "JsonIO.hpp"
#include "MilleFiles.hpp"
#include "ParamWriter.hpp"
#include "RuntimeStructs.hpp"

#include <cstdlib>
#include <exception>
#include <filesystem>
#include <fmt/format.h>
#include <format>
#include <fstream>
#include <print>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>

struct Data;

namespace
{
    constexpr auto EXAMPLE_CONF_NAME = std::string_view{ "example_conf.json" };
    constexpr auto DEFAULT_OUTPUT_FOLDER = std::string_view{ "test" };

    void generate_example_config(std::string_view example_config_name)
    {
        std::println("Creating example: {}", example_config_name);
        JsonIO::write_file(example_config_name, Config{});
    }

    Config get_config(std::string_view config_path)
    {
        const auto config_exists = std::ifstream{ std::string{ config_path } }.good();
        if (!config_exists)
        {
            std::println("Invalid config.");
            generate_example_config(EXAMPLE_CONF_NAME);
            config_path = EXAMPLE_CONF_NAME;
        }

        const auto json_path = std::string_view{ config_path };

        return JsonIO::get_data<Config>(json_path);
    };

} // namespace

int main(int argc, char** argv)
{
    auto config_path = std::string{ "conf.json" };
    auto example_config_name = std::string{ EXAMPLE_CONF_NAME };

    auto show_detector_list = false;
    auto generate_example_conf_only = false;

    auto generator_app = CLI::App{ "Generate data for a configurable detector" };

    generator_app
        .add_option(
            "-c , --config", config_path, "Set path for config file. If it does not exist an example will be generated")
        ->capture_default_str();

    generator_app.add_flag(
        "-l , --list-detector-types", show_detector_list, "Set path for ROOT file path and filename");

    auto* opt_create_default = generator_app
                                   .add_option(" --create-default-json",
                                               example_config_name,
                                               "Creates a default JSON configuration. Simulation is not run")
                                   ->capture_default_str()
                                   ->expected(0, 1);

    CLI11_PARSE(generator_app, argc, argv);

    if (show_detector_list)
    {
        DetectorUtils::list_types();
        std::exit(EXIT_SUCCESS);
    }

    try
    {
        // if config file doest not exist. create example
        generate_example_conf_only = opt_create_default->count() > 0;

        if (generate_example_conf_only)
        {
            generate_example_config(example_config_name);
            std::exit(EXIT_SUCCESS);
        }

        const auto config = get_config(config_path);

        FileUtils::create_dir(config.data_root_dir);

        auto working_dir = [&config]()
        {
            if (config.use_date_naming)
            {
                return FileUtils::get_datetime_subdir(config.data_root_dir);
            }
            const auto default_output_dir_full =
                std::filesystem::path(std::filesystem::path{ config.data_root_dir } / DEFAULT_OUTPUT_FOLDER);
            std::filesystem::create_directory(default_output_dir_full);
            return default_output_dir_full;
        }();

        for (const auto& detector_config : config.detectors)
        {
            // Skip data generation if not enabled in config
            if (!detector_config.enabled)
            {
                continue;
            }

            const auto spec = detector_config.spec;
            const auto type = DetectorUtils::get_type(spec.type);

            // check if detectortype can be determined
            if (!type.has_value())
            {
                std::println("Detector type unknown. Use -l to list available options");
                std::exit(EXIT_FAILURE);
            }

            const auto overwrite_detector_params = !detector_config.param_overwrite_path.empty();
            auto detector_variant = [overwrite_detector_params,
                                     &true_val_subsitution_path = detector_config.param_overwrite_path,
                                     &type,
                                     &spec]()
            {
                if (overwrite_detector_params)
                {
                    std::println("Overriding true values with {}", true_val_subsitution_path);
                    const auto param_data =
                        JsonIO::get_data<ParamDataCollection>(fs::absolute(true_val_subsitution_path).string());
                    return DetectorFactory::make_detector(
                        type.value(), spec, param_data.data.at(std::string{ ParamConstants::TRUE_NAME }));
                }
                return DetectorFactory::make_detector(type.value(), spec);
            }();

            const auto detector_name = detector_config.name;

            std::println("Saving simulated data for {} at: {}", detector_name, working_dir.string());

            std::visit(
                [overwrite_detector_params,
                 &generation = config.generation,
                 &detector_name,
                 &working_dir,
                 &spec,
                 &detector_config,
                 &config](auto& detector)
                {
                    detector.set_module_spacing(spec.module_spacing);
                    detector.set_module_width(spec.module_width);

                    if (!overwrite_detector_params)
                    {
                        detector.init(spec.parameter_ranges, spec.stddevs);
                    }

                    auto det_metadata = Detector::Metadata{ .name = detector_name,
                                                            .param_names = DetectorUtils::get_param_names(spec) };
                    detector.set_metadata(std::move(det_metadata));
                    const auto det_name = detector.get_name();

                    auto param_writer = ParamWriter();

                    auto detector_state = detector.get_detector_state();

                    param_writer.append_data(ParamConstants::TRUE_NAME, detector_state);

                    // Save initial parameters
                    auto init_param_pair = InitParamGen::get_initial_parameters(
                        detector, detector_config.mille_config.fixed_parameters, detector_config.init_err_factor);

                    const auto init_param_data =
                        ParamDataIO::transform_to_param_data(init_param_pair, detector.get_param_names());

                    param_writer.append_data(ParamConstants::INIT_NAME, init_param_data);

                    // Save transformed init
                    using detectorType = std::remove_cvref_t<decltype(detector)>;
                    if constexpr (needsParameterTransformation<detectorType>)
                    {
                        const auto init_param_pair_t = detector.get_transformed_parameters(init_param_pair);
                        const auto init_param_data_t =
                            ParamDataIO::transform_to_param_data(init_param_pair_t, detector.get_param_names());
                        param_writer.append_data(ParamConstants::INIT_NAME_T, init_param_data_t);

                        if (config.debug_mode)
                        {

                            const auto param_true_t = detector.get_transformed_parameters();
                            ;
                            param_writer.append_data(
                                ParamConstants::TRUE_NAME_T,
                                ParamDataIO::transform_to_param_data(param_true_t, detector.get_param_names()));
                        }
                    }

                    param_writer.write(FileUtils::merge_paths_to_str(
                        working_dir,
                        std::format("{}_{}", detector.get_name(), ParamConstants::GENERATION_FILENAME_POST)));

                    // Create and fill root file
                    const auto root_file_name = fmt::format("{}{}", det_name, MilleFiles::root_file_base);

                    std::filesystem::create_directory(working_dir / "millepede");
                    auto writer = DataWriter{ FileUtils::merge_paths_to_str(working_dir / "millepede", root_file_name),
                                              detector.get_num_modules() };
                    EventGenerator::event_fill_loop(
                        detector, generation.num_events, generation.distribution_mix, spec, writer);
                },
                detector_variant);
        }
        // Copy config into output folder
        FileUtils::copy_file(
            config_path,
            FileUtils::merge_paths_to_str(working_dir, std::filesystem::path{ ConfigConstants::ARCHIVED_CONFIG_NAME }),
            true);
    }
    catch (std::exception& e)
    {
        std::println("Failed to generate data: {}", e.what());
    }
}
