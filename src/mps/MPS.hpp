#pragma once

#include "mps/data/EventData.hpp"
#include "mps/data_generation/EventGenerator.hpp"
#include "mps/data_generation/InitParamGenerator.hpp"
#include "mps/detector_utils/DetectorTypes.hpp"
#include "mps/detectors/GeneralizedDetector.hpp" // IWYU pragma: keep
#include "mps/detectors/QuadraticDetector.hpp"   // IWYU pragma: keep
#include "mps/detectors/SimpleDetector.hpp"      // IWYU pragma: keep
#include "mps/millepede/MillePedeAdaptor.hpp"
#include <memory>
#include <print>

namespace mps
{
    struct MPSConfig
    {
        GenerationConfig generation{};
        DetectorConfig detector{};
    };

    template <DetectorType detector_type>
    class MPS
    {
      public:
        explicit MPS(const MPSConfig& config)
            : config_{ &config }
        {
        }
        using DetectorClass = DetectorTypeClass<detector_type>;

        void init()
        {
            const auto& detector_config = config_->detector;
            const auto& spec = detector_config.spec;
            detector_ = std::make_unique<DetectorClass>(spec);

            detector_->set_module_spacing(spec.module_spacing);
            detector_->set_module_width(spec.module_width);
            detector_->set_param_names(spec.parameter_names);
            detector_->init(spec.parameter_ranges, spec.stddevs);
            detector_->set_metadata({ .name = detector_config.name, .param_names = spec.parameter_names });
            set_init_pars();
        }

        void set_init_t_pars(const std::map<std::string, std::vector<double>>& pars)
        {
            init_parameters_t_.first = pars;
            init_parameters_ = detector_->get_inverse_transformed_parameters(init_parameters_t_);
        }

        auto generate_one_entry_data(bool use_init_value = true) -> std::span<const centipede::EntryPoint<>>
        {

            return use_init_value ? generate_one_entry_data(get_init_pars()) : generate_one_entry_data(get_true_pars());
        }

        auto generate_one_entry_data(const std::map<std::string, std::vector<double>>& pars)
            -> std::span<const centipede::EntryPoint<>>
        {
            const auto& spec = config_->detector.spec;
            const auto detector_width = spec.module_spacing * detector_->get_num_modules();
            auto is_ok = EventGenerator::fill_event(
                data_buffer_, *detector_, spec.module_height, detector_width, config_->generation.distribution_mix);
            if (not is_ok)
            {
                std::println(stderr, "ERROR: data generation failed");
                return {};
            }
            return convert_sim_data_to_mille_point(data_buffer_, local_fits_, entry_buffer_, pars);
        }

        auto create_true_t_global_idx_map() -> auto
        {
            return detector_->create_transformed_true_map();
        }

        auto get_true_pars() const -> const auto&
        {
            return detector_->get_params_vec_ref();
        }

        auto get_true_pars_errors() const -> const auto&
        {
            return detector_->get_stddev_vec_ref();
        }

        auto get_true_pars_t() const -> const auto&
        {
            return true_parameters_t_.first;
        }

        auto get_init_pars_t() const -> const auto&
        {
            return init_parameters_t_.first;
        }

        auto get_init_pars_t_errors() const -> const auto&
        {
            return init_parameters_t_.second;
        }

        auto get_init_pars() const -> const auto&
        {
            return init_parameters_.first;
        }

        auto get_init_pars_errors() const -> const auto&
        {
            return init_parameters_.second;
        }

        auto get_event_data() const -> const mps::Data&
        {
            return data_buffer_;
        }

        auto get_local_fits() const -> const std::vector<double>&
        {
            return local_fits_;
        }

        auto get_local_fit_values() const -> const mps::MillePedeAdaptor::FitInput&
        {
            return local_fit_values_;
        }

        auto get_inverse_transform(
            std::tuple<const PerParamModuleValue&, const PerParamModuleValue&> params_stddev_pair) const -> auto
        {
            return detector_->get_inverse_transformed_parameters(params_stddev_pair);
        }

      private:
        const MPSConfig* config_ = nullptr;
        std::unique_ptr<DetectorClass> detector_ = nullptr;
        mps::Data data_buffer_;
        std::vector<double> local_fits_;
        std::vector<centipede::EntryPoint<>> entry_buffer_;
        mps::MillePedeAdaptor::FitInput local_fit_values_;

        PerParamModulePair init_parameters_;
        PerParamModulePair init_parameters_t_;
        PerParamModulePair true_parameters_t_;

        auto convert_sim_data_to_mille_point(const mps::Data& evt,
                                             std::vector<double>& local_fits,
                                             std::vector<centipede::EntryPoint<>>& entrypoints,
                                             const PerParamModuleValue& pars)
            -> std::span<const centipede::EntryPoint<>>
        {
            local_fits.clear();
            const auto& config = config_->detector.mille_config;
            const auto& detector = *detector_;
            if (evt.size() < static_cast<size_t>(config.min_hit_filter))
            {
                return {};
            }

            const auto res = MillePedeAdaptor::get_init_local_param(detector, local_fit_values_, evt, pars);
            if (not res)
            {
                return {};
            }
            const auto& loc_fit_res = res.value();
            local_fits.push_back(loc_fit_res.slope);
            local_fits.push_back(loc_fit_res.offset);

            const auto m_0 = static_cast<float>(loc_fit_res.slope);
            // const auto sigma = std::abs(detector.get_module_width() * m_0);
            const auto sigma = 0.;
            const auto n_points = evt.size();
            auto entry_span = get_view_of(n_points, entrypoints);

            for (auto [module_data, entrypoint] : std::ranges::views::zip(evt.points, entry_span))
            {
                // const auto y_0 = (m_0 * x_meas) + loc_fit_res.offset;

                // const auto full_sigma =
                //     std::sqrt(sigma * sigma + loc_fit_res.slope_err * y_0 * loc_fit_res.slope_err * y_0 +
                //               loc_fit_res.offset_err * loc_fit_res.offset_err);
                const auto full_sigma = sigma;
                // auto loc_derivs_inner = { static_cast<float>(x_meas), 1.0F }; // slope, offset

                detector.get_mille_point(module_data, entrypoint, full_sigma);
            }
            return entry_span;
        }

        static auto get_view_of(std::size_t num, std::vector<centipede::EntryPoint<>>& entrypoints)
            -> std::span<centipede::EntryPoint<>>
        {
            if (num > entrypoints.size())
            {
                entrypoints.resize(num);
            }
            return std::span{ entrypoints | std::views::take(num) };
        }

        void set_init_pars()
        {
            const auto& detector_config = config_->detector;
            true_parameters_t_ =
                detector_->get_transformed_parameters(std::tie(get_true_pars(), get_true_pars_errors()));
            init_parameters_t_ = mps::InitParamGen::get_initial_parameters(
                true_parameters_t_, detector_config.mille_config.fixed_parameters, detector_config.init_sigma);
            init_parameters_ = detector_->get_inverse_transformed_parameters(init_parameters_t_);
        }
    };

} // namespace mps
