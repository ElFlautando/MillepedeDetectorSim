#include "CLI/CLI.hpp"
#include "mps/detector_utils/DetectorUtils.hpp"
#include "mps/detector_utils/InitDetector.hpp"
#include "mps/detectors/DetectorConcept.hpp"
#include "mps/json/ConfigStructure.hpp"
#include "mps/json/JsonIO.hpp"
#include "mps/json/ParamWriter.hpp"
#include "mps/json/RuntimeStructs.hpp"
#include "mps/millepede/MilleFiles.hpp"
#include "mps/millepede/MillePedeAdaptor.hpp"
#include "mps/millepede/PedeLauncher.hpp"
#include "mps/millepede/PedeResParser.hpp"
#include "mps/utils/DataUtils.hpp"
#include "mps/utils/FileUtils.hpp"

#include <exception>
#include <filesystem>
#include <fmt/format.h>
#include <format>
#include <magic_enum/magic_enum.hpp>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>

namespace fs = std::filesystem;

namespace mps
{
    namespace
    {
        std::string launch_pede(std::string_view detector_name,
                                const auto& working_dir,
                                const auto& bin_dir,
                                const MilleFiles::MilleFiles& mille_files)
        {
            auto launcher = PedeLauncher();
            launcher.set_steer_filename(mille_files.steer_file);
            launcher.set_working_dir(working_dir.string());
            launcher.set_binary_dir(bin_dir);
            launcher.set_parameter_filename(mille_files.parameters_file);
            launcher.launch();
            return launcher.end(detector_name);
        }
    } // namespace

} // namespace mps

int main(int argc, char** argv)
{
    // Mandatory
    auto config_path = std::string_view{ "config.json" };
    auto working_dir = fs::path{ "." };

    CLI::App mille_app{ "Consumes track data from ROOT and creates a mille.bin data file  along the steerfile.txt for "
                        "calibration with Millepede-II." };

    mille_app.add_option("-c , --config", config_path, "Set config file trackdata path for reading.")->required();
    mille_app.add_option("-d , --dir", working_dir, "Set work directory for data in and output.");

    CLI11_PARSE(mille_app, argc, argv);

    auto mille = mps::MillePedeAdaptor{};

    try
    {
        auto config = mps::JsonIO::get_data<mps::Config>(fs::absolute(config_path).string());
        working_dir = fs::absolute(fs::path{ working_dir }).string();

        for (auto [detector_idx, detector_config] : std::ranges::views::enumerate(config.detectors))
        {

            if (!detector_config.enabled)
            {
                continue;
            }

            const auto& detector_name = detector_config.name;
            auto generated_param_data =
                mps::JsonIO::get_data<mps::ParamDataCollection>(
                    mps::FileUtils::merge_paths_to_str(
                        working_dir,
                        fmt::format("{}_{}", detector_name, mps::ParamConstants::GENERATION_FILENAME_POST)))
                    .data;

            auto spec = detector_config.spec;

            const auto type = mps::DetectorUtils::get_type(spec.type).value();
            auto detector_variant = mps::DetectorFactory::make_detector(
                type, spec, generated_param_data[std::string{ mps::ParamConstants::INIT_NAME }]);

            std::visit(
                [&working_dir,
                 &mille,
                 &spec,
                 &mille_config = detector_config.mille_config,
                 detector_name = detector_config.name,
                 &detector_config,
                 &config,
                 &generated_param_data](auto& detector)
                {
                    const auto param_names = mps::DetectorUtils::get_param_names(spec);
                    detector.set_name(std::move(detector_name));
                    detector.set_param_names(std::move(param_names));
                    const auto mille_files = MilleFiles::get_mille_files(detector.get_name());

                    const auto pede_init_key =
                        generated_param_data.contains(std::string{ mps::ParamConstants::INIT_NAME_T })
                            ? mps::ParamConstants::INIT_NAME_T
                            : mps::ParamConstants::INIT_NAME;
                    const auto& param_init_data = generated_param_data[std::string{ pede_init_key }];
                    const auto pede_init_vals = mps::ParamDataIO::transform_to_param_module_pair(param_init_data);

                    mille.set_working_dir(working_dir / fs::path("millepede"));
                    mille.write_mille(
                        mille_files.root_file, mille_files.mille_file, detector, mille_config, config.debug_mode);
                    mille.write_steer_file(detector, mille_config, mille_files, pede_init_vals);

                    const auto bin_dir = mps::FileUtils::get_exe_dir();
                    // TODO : clean up working_dir
                    auto result_path =
                        mps::launch_pede(detector_name, working_dir / fs::path("millepede"), bin_dir, mille_files);
                    auto result_parser = mps::PedeResParser();
                    auto pede_results = result_parser.parse_result(result_path, 1);

                    auto pede_res = mille.decode_pede_results(pede_results, detector);

                    using Detector_t = std::remove_cvref_t<decltype(detector)>;

                    auto param_writer = mps::ParamWriter();

                    // pede result is difference. apply difference on initial values
                    // Do this before possible inverse transformation
                    pede_res = DataUtils::add(pede_init_vals, pede_res);

                    if constexpr (mps::needsParameterTransformation<Detector_t>)
                    {
                        if (config.debug_mode)
                        {
                            const auto pede_res_data_t = mps::ParamDataIO::transform_to_param_data(
                                pede_res.first, pede_res.second, detector.get_param_names());
                            param_writer.append_data(mps::ParamConstants::RESULT_NAME_T, pede_res_data_t);
                        }
                        // Overwrite pede_res with inverse trafo
                        pede_res = detector.get_inverse_transformed_parameters(pede_res);
                    }

                    const auto pede_res_data = mps::ParamDataIO::transform_to_param_data(
                        pede_res.first, pede_res.second, detector.get_param_names());
                    param_writer.append_data(mps::ParamConstants::RESULT_NAME, pede_res_data);
                    param_writer.write(mps::FileUtils::merge_paths_to_str(
                        working_dir,
                        fmt::format("{}_{}", detector.get_name(), mps::ParamConstants::RESULT_FILENAME_POST)));
                },
                detector_variant);
        }
    }
    catch (const std::exception& e)
    {
        std::println("Failed to generate data: {}", e.what());
    }
}
