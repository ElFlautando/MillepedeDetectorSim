#pragma once

#include "mps/data/EventData.hpp"
#include "mps/detectors/DetectorConcept.hpp"
#include "mps/fitter/Fitter.hpp"
#include "mps/json/ConfigStructure.hpp"
#include "mps/json/RuntimeStructs.hpp"
#include "mps/millepede/MilleFiles.hpp"
#include "mps/utils/CommonAlias.hpp"
#include "mps/utils/DataUtils.hpp"
#include "mps/utils/HistWriter.hpp"
#include <ROOT/RNTupleReader.hxx>
#include <RtypesCore.h>
#include <TDirectory.h>
#include <TFile.h>
#include <TH1.h>
#include <algorithm>
#include <centipede/centipede.hpp>
#include <filesystem>
#include <fmt/format.h>
#include <magic_enum/magic_enum.hpp>
#include <print>
#include <ranges>
#include <string_view>
#include <vector>

namespace fs = std::filesystem;

constexpr auto SIGMA = 0.05F;
constexpr auto BUFFER_SIZE = 50000;

namespace mps
{
    class MillePedeAdaptor
    {
      public:
        struct FitInput
        {
            std::vector<double> x_values;
            std::vector<double> y_values;
            std::vector<double> x_errs;
            std::vector<double> y_errs;

            void clear()
            {
                x_values.clear();
                y_values.clear();
                x_errs.clear();
                y_errs.clear();
            }
        };

        void write_mille(std::string_view root_file_path,
                         std::string_view mille_bin_path,
                         const DetectorConcept auto& detector,
                         const MilleConfig& config,
                         bool debug_mode

        ) const;
        // void write_steer_file(const DetectorConcept auto& detector,
        //                       const MilleConfig& config,
        //                       const MilleFiles::MilleFiles& mille_files,
        //                       const PerParamModulePair& init_param_presigma_pairs) const;
        void set_working_dir(const auto& working_dir)
        {
            working_dir_ = working_dir;
        }
        // [[nodiscard]] auto decode_pede_results(const std::vector<PedeResultEntry>& result_entries,
        //                                        const DetectorConcept auto& detector) const -> PerParamModulePair;

        static auto get_init_local_param(const DetectorConcept auto& detector,
                                         auto& fit_data,
                                         const auto& event,
                                         const PerParamModuleValue& param_init_vals) -> std::optional<Fitter::Result>
        {
            const auto num_meas = event.size();

            // TODO : dont need to recalculate this every time
            fit_data.clear();
            fit_data.x_errs.resize(num_meas, detector.get_module_width());
            fit_data.y_errs.resize(num_meas, SIGMA);

            fit_data.x_values.reserve(num_meas);
            fit_data.y_values.reserve(num_meas);

            std::ranges::transform(event.points, std::back_inserter(fit_data.x_values), &ModuleData::x);
            std::ranges::transform(event.points,
                                   std::back_inserter(fit_data.y_values),
                                   [&detector, &param_init_vals](const auto& point) -> auto
                                   {
                                       return detector.get_local_fit_y(
                                           point.y, DataUtils::get_module_params(param_init_vals, point.module_id));
                                   });

            // auto fitter = Fitter{};
            return mps::Fitter::fit(fit_data.x_values, fit_data.x_errs, fit_data.y_values, fit_data.y_errs);
        }

        static auto get_init_local_param(const DetectorConcept auto& detector,
                                         const auto& event,
                                         const PerParamModuleValue& param_init_vals) -> std::optional<Fitter::Result>
        {
            auto fit_values = FitInput{};
            return get_init_local_param(detector, fit_values, event, param_init_vals);
        }

      private:
        fs::path working_dir_{ "." };

        static auto fit_locals(const std::vector<double>& x_vals,
                               const std::vector<double>& x_errs,
                               const std::vector<double>& y_vals,
                               const std::vector<double>& y_errs) -> std::optional<Fitter::Result>;
    };

    void MillePedeAdaptor::write_mille(std::string_view root_file_path,
                                       std::string_view mille_bin_path,
                                       const DetectorConcept auto& detector,
                                       const MilleConfig& config,
                                       bool debug_mode) const
    {

        auto tuple_reader =
            ROOT::RNTupleReader::Open("data", fs::path(fs::path{ working_dir_ } / fs::path{ root_file_path }).string());
        auto evt_data = tuple_reader->GetView<Data>("Events");

        auto mille_writer = centipede::writer::Binary({
            .out_filename =
                std::string{
                    fs::absolute(fs::path{ working_dir_ } / fs::path{ mille_bin_path }).string(),
                },
            .max_bufferpoint_size = BUFFER_SIZE,
        });

        auto hist_writer = std::optional<HistWriter>();
        if (debug_mode)
        {
            const auto hist_path =
                fs::path(fs::path{ working_dir_ } / fmt::format("{}_hist.root", detector.get_name()));
            hist_writer.emplace(hist_path.c_str());
            hist_writer->add("r_meas_hist", "Residue hist", 100, -0.5, 0.5);
            hist_writer->add("chi_hist", "Chi sq hist", 200, 0, 11.0);
            hist_writer->add("r_meas_mods",
                             "Residue per module hist ",
                             detector.get_num_modules(),
                             0,
                             detector.get_num_modules() - 1,
                             500,
                             -0.20,
                             0.2);
        }

        auto num_datapoints = 0;
        for (auto evt_idx : tuple_reader->GetEntryRange())
        {
            const auto evt = evt_data(evt_idx);

            // Skip tracks with less than min_samplesize datapoints
            if (evt.size() < static_cast<size_t>(config.min_hit_filter))
            {
                continue;
            }

            ++num_datapoints;

            const auto res = get_init_local_param(detector, evt, detector.get_params_vec_ref());

            if (not res)
            {
                return;
            }
            const auto& loc_fit_res = res.value();

            const auto m_0 = loc_fit_res.slope;
            const auto variance = std::pow(detector.get_module_width() * m_0, 2);

            auto datapoint = centipede::EntryPoint{};
            for (const auto& point : evt.points)
            {
                // const auto y_0 = m_0 * point.x + loc_fit_res.offset;

                const auto sigma = std::sqrt(variance + loc_fit_res.slope_err * point.x * point.x +
                                             loc_fit_res.offset_err + +2 * point.x * loc_fit_res.cov_var);

                // auto loc_derivs_inner = { static_cast<float>(point.x), 1.0F };

                detector.get_mille_point(point, datapoint, sigma);
                // detector.get_mille_point(y_meas, y_0, module_idx, loc_derivs_inner, datapoint, sigma);

                if (hist_writer)
                {
                    hist_writer->fill("r_meas_hist", datapoint.get_measurement().value);
                    hist_writer->fill("chi_hist", loc_fit_res.chi2);
                    hist_writer->fill(
                        "r_meas_mods", static_cast<float>(point.module_id), datapoint.get_measurement().value);
                }

                [[maybe_unused]] auto is_ok = mille_writer.add_entrypoint(datapoint);
            }
            [[maybe_unused]] auto is_ok = mille_writer.write_current_entry();
        }
        mille_writer.close();
        std::println("Written: {} datapoints to {}", num_datapoints, mille_bin_path);
    }

    // void MillePedeAdaptor::write_steer_file(const DetectorConcept auto& detector,
    //                                         const MilleConfig& config,
    //                                         const MilleFiles::MilleFiles& mille_files,
    //                                         const PerParamModulePair& init_param_presigma_pairs) const
    // {
    //     auto steer_writer = millepede::SteerWriter();

    //     steer_writer.set_filepath(fs::absolute(working_dir_ / fs::path{ mille_files.steer_file }).string());
    //     steer_writer.set_data_filepath(fs::absolute(working_dir_ / fs::path{ mille_files.mille_file }).string());
    //     steer_writer.set_parameter_file(fs::absolute(working_dir_ / fs::path{ mille_files.parameters_file
    //     }).string());

    //     const auto num_modules = detector.get_num_modules();
    //     const auto num_params = detector.get_num_params();

    //     // Iterate trough modules
    //     for (const auto module_idx : std::views::iota(size_t{ 0 }, num_modules))
    //     {
    //         // Iterate trough parameters
    //         for (const auto param_idx : std::views::iota(size_t{ 0 }, num_params))
    //         {
    //             const auto init_value =
    //                 config.force_zero_init_vals ? 0.0F : init_param_presigma_pairs.first[param_idx][module_idx];
    //             const auto presigma = init_param_presigma_pairs.second[param_idx][module_idx];
    //             const auto label = module_idx * num_params + param_idx + 1;
    //             steer_writer.add_parameter_default(static_cast<int>(label), { 0, presigma });
    //         }
    //     }

    //     auto pede_method = magic_enum::enum_cast<millepede::PedeMethod>(config.pede_method);
    //     if (!pede_method.has_value())
    //     {
    //         throw std::runtime_error("Unknown pede method. List at: github.com/YanzhaoW/Millepede-II");
    //     }

    //     steer_writer.add_method(pede_method.value(), { config.iterations, config.convergence_limit });
    //     steer_writer.write();
    // }

    // auto MillePedeAdaptor::decode_pede_results(const std::vector<PedeResultEntry>& result_entries,
    //                                            const DetectorConcept auto& detector) const -> PerParamModulePair
    // {

    //     const auto num_params = detector.get_num_params();
    //     const auto num_modules = detector.get_num_modules();
    //     auto res_param_values = PerParamModuleValue{};
    //     auto res_stddev_values = PerParamModuleValue{};

    //     for (auto [entry_idx, entry] : std::ranges::views::enumerate(result_entries))
    //     {
    //         auto param_idx = (entry.label - 1) % detector.get_num_params();
    //         auto module_idx = ((entry.label - 1) - param_idx) / detector.get_num_params();

    //         res_param_values[param_idx].resize(num_modules);
    //         res_stddev_values[param_idx].resize(num_modules);

    //         res_param_values[param_idx][module_idx] = entry.value;
    //         res_stddev_values[param_idx][module_idx] = entry.error;
    //     }

    //     return std::pair{ res_param_values, res_stddev_values };
    // }
} // namespace mps
