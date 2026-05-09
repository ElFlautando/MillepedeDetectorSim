#pragma once

#include "CommonAlias.hpp"
#include "ConfigStructure.hpp"
#include "DataUtils.hpp"
#include "DetectorConcept.hpp"
#include "EventData.hpp"
#include "Fitter.hpp"
#include "HistWriter.hpp"
#include "MilleFiles.hpp"
#include "MilleWriter.hpp"
#include "RuntimeStructs.hpp"
#include "SteerWriter.hpp"

#include <ROOT/RNTupleReader.hxx>
#include <RtypesCore.h>
#include <TDirectory.h>
#include <TFile.h>
#include <TH1.h>
#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fmt/format.h>
#include <magic_enum/magic_enum.hpp>
#include <memory>
#include <optional>
#include <print>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

constexpr auto SIGMA = 0.05F;
constexpr auto MIN_STDDEV = 0.001F;
constexpr auto BUFFER_SIZE = 50000;

namespace fs = std::filesystem;

class MillePedeAdaptor
{
  public:
    void write_mille(std::string_view root_file_path,
                     std::string_view mille_bin_path,
                     const DetectorConcept auto& detector,
                     const MilleConfig& config,
                     bool debug_mode

    ) const;
    void write_steer_file(const DetectorConcept auto& detector,
                          const MilleConfig& config,
                          const MilleFiles::MilleFiles& mille_files,
                          const PerParamModulePair& init_param_presigma_pairs) const;
    void set_working_dir(const auto& working_dir) { working_dir_ = working_dir; }
    [[nodiscard]] auto decode_pede_results(const std::vector<PedeResultEntry>& result_entries,
                                           const DetectorConcept auto& detector) const -> PerParamModulePair;

  private:
    fs::path working_dir_{ "." };

    auto get_init_local_param(const DetectorConcept auto& detector,
                              const auto& event,
                              const PerParamModuleValue& param_init_vals) const
    {

        const auto num_meas = event.x.size();

        // TODO : dont need to recalculate this evey time
        auto x_err = std::vector<double>(num_meas);
        auto y_err = std::vector<double>(num_meas);
        std::ranges::fill(x_err, detector.get_module_width());
        std::ranges::fill(y_err, SIGMA);

        auto y_vals = std::vector<double>{};
        y_vals.reserve(num_meas);

        for (const auto& [meas_idx, y_meas] : std::ranges::views::enumerate(event.y))
        {
            const auto module_idx = event.module_id[meas_idx];
            y_vals.push_back(
                detector.get_local_fit_y(y_meas, DataUtils::get_module_params(param_init_vals, module_idx)));
        }

        auto fitter = Fitter{};
        const auto res = fitter.fit(event.x, x_err, y_vals, y_err);
        return std::tuple{ res->Parameter(0), res->Parameter(1), res->Chi2(), res->Errors() };
    }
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

    auto mille_writer = millepede::MilleWriter(
        std::string{ fs::absolute(fs::path{ working_dir_ } / fs::path{ mille_bin_path }).string() });

    mille_writer.set_buffer_size(BUFFER_SIZE);

    auto hist_writer = std::optional<HistWriter>();
    if (debug_mode)
    {
        const auto hist_path = fs::path(fs::path{ working_dir_ } / fmt::format("{}_hist.root", detector.get_name()));
        hist_writer.emplace(hist_path.c_str());
        hist_writer->add("r_meas_hist", "Residue hist", 100, -0.5, 0.5);
        hist_writer->add("chi_hist", "Chi sq hist", 200, 0, 11.0);
        // hist_writer->add("sign_m", "sign_m", 300, -0.4, 0.4);
        // hist_writer->add("sign_c", "sign_c", 300, -0.4, 0.4);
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
        if (evt.x.size() < static_cast<size_t>(config.min_hit_filter))
        {
            continue;
        }

        ++num_datapoints;

        const auto loc_fit_res = get_init_local_param(detector, evt, detector.get_params_vec_ref());

        // std::println("!!! true: m: {} , c: {}", std::tan(evt.theta), evt.offset);
        // std::println("!!! fit: m: {} , c: {}", loc_fit_res.first, loc_fit_res.second);
        // std::println("!!! mods {}", evt.module_id);
        // std::println(" ---");
        const auto diff_m = std::get<0>(loc_fit_res) - std::tan(evt.theta);
        const auto diff_c = std::get<1>(loc_fit_res) - evt.offset;

        // std::println("!!! sign: {}, dm: {} , dc: {}",
        //              (std::get<0>(loc_fit_res) > 0 ? "+" : "-"),
        //              std::get<0>(loc_fit_res) - std::tan(evt.theta),
        //              std::get<1>(loc_fit_res) - evt.offset);
        // hist_writer->fill("sign_m", diff_m);
        // hist_writer->fill("sign_c", diff_c);

        const auto m_0 = std::get<0>(loc_fit_res);
        // const auto sigma = std::abs(detector.get_module_width() * m_0 / 2);
        const auto sigma = std::abs(detector.get_module_width() * m_0);
        // const auto sigma_rest = ;

        // std::println("sigma {}", sigma);
        // std::println("err_m {}, err_c {}", std::get<3>(loc_fit_res)[0], std::get<3>(loc_fit_res)[1]);
        // std::println("sigma_rest {}", sigma_rest);

        for (auto [module_idx, x_meas, y_meas] : std::ranges::views::zip(evt.module_id, evt.x, evt.y))
        {
            const auto y_0 = m_0 * x_meas + std::get<1>(loc_fit_res);

            const auto full_sigma = std::sqrt(std::pow(sigma, 2) + std::pow(std::get<3>(loc_fit_res)[0] * y_0, 2) +
                                              std::pow(std::get<3>(loc_fit_res)[1], 2));

            auto datapoint = millepede::MilleDataPoint{};
            auto loc_derivs_inner = { static_cast<float>(x_meas), 1.0F };

            // FIXME : DEBUG full_sigma
            datapoint = detector.get_mille_point(y_meas, y_0, module_idx, loc_derivs_inner, full_sigma);

            if (hist_writer)
            {
                hist_writer->fill("r_meas_hist", datapoint.measurement);
                hist_writer->fill("chi_hist", std::get<2>(loc_fit_res));
                hist_writer->fill("r_meas_mods", static_cast<float>(module_idx), datapoint.measurement);
            }

            mille_writer.mille(datapoint);
        }
        mille_writer.end();
    }
    mille_writer.close();
    std::println("Written: {} datapoints to {}", num_datapoints, mille_bin_path);
}

void MillePedeAdaptor::write_steer_file(const DetectorConcept auto& detector,
                                        const MilleConfig& config,
                                        const MilleFiles::MilleFiles& mille_files,
                                        const PerParamModulePair& init_param_presigma_pairs) const
{
    auto steer_writer = millepede::SteerWriter();

    steer_writer.set_filepath(fs::absolute(working_dir_ / fs::path{ mille_files.steer_file }).string());
    steer_writer.set_data_filepath(fs::absolute(working_dir_ / fs::path{ mille_files.mille_file }).string());
    steer_writer.set_parameter_file(fs::absolute(working_dir_ / fs::path{ mille_files.parameters_file }).string());

    const auto num_modules = detector.get_num_modules();
    const auto num_params = detector.get_num_params();

    // Iterate trough modules
    for (const auto module_idx : std::views::iota(size_t{ 0 }, num_modules))
    {
        // Iterate trough parameters
        for (const auto param_idx : std::views::iota(size_t{ 0 }, num_params))
        {
            const auto init_value =
                config.force_zero_init_vals ? 0.0F : init_param_presigma_pairs.first[param_idx][module_idx];
            const auto presigma = init_param_presigma_pairs.second[param_idx][module_idx];
            const auto label = module_idx * num_params + param_idx + 1;
            steer_writer.add_parameter_default(static_cast<int>(label), { 0, presigma });
        }
    }

    auto pede_method = magic_enum::enum_cast<millepede::PedeMethod>(config.pede_method);
    if (!pede_method.has_value())
    {
        throw std::runtime_error("Unknown pede method. List at: github.com/YanzhaoW/Millepede-II");
    }

    steer_writer.add_method(pede_method.value(), { config.iterations, config.convergence_limit });
    steer_writer.write();
}

auto MillePedeAdaptor::decode_pede_results(const std::vector<PedeResultEntry>& result_entries,
                                           const DetectorConcept auto& detector) const -> PerParamModulePair
{

    const auto num_params = detector.get_num_params();
    const auto num_modules = detector.get_num_modules();
    auto res_param_values = PerParamModuleValue(num_params);
    auto res_stddev_values = PerParamModuleValue(num_params);

    for (auto [entry_idx, entry] : std::ranges::views::enumerate(result_entries))
    {
        auto param_idx = (entry.label - 1) % detector.get_num_params();
        auto module_idx = ((entry.label - 1) - param_idx) / detector.get_num_params();

        res_param_values[param_idx].resize(num_modules);
        res_stddev_values[param_idx].resize(num_modules);

        res_param_values[param_idx][module_idx] = entry.value;
        res_stddev_values[param_idx][module_idx] = entry.error;
    }

    return std::pair{ res_param_values, res_stddev_values };
}
