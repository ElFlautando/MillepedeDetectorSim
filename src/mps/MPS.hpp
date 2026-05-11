#pragma once

#include "mps/data/EventData.hpp"
#include "mps/data_generation/EventGenerator.hpp"
#include "mps/detector_utils/DetectorTypes.hpp"
#include "mps/detector_utils/DetectorUtils.hpp"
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
            detector_->init(spec.parameter_ranges, spec.stddevs);
            detector_->set_metadata(
                { .name = detector_config.name, .param_names = mps::DetectorUtils::get_param_names(spec) });
        }

        auto generate_one_entry_data() -> std::span<const mps::MilleEntryPoint>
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
            return convert_sim_data_to_mille_point(data_buffer_, entry_buffer_);
        }

      private:
        const MPSConfig* config_ = nullptr;
        std::unique_ptr<DetectorClass> detector_ = nullptr;
        mps::Data data_buffer_;
        std::vector<mps::MilleEntryPoint> entry_buffer_;

        auto convert_sim_data_to_mille_point(const mps::Data& evt, std::vector<mps::MilleEntryPoint>& entrypoints)
            -> std::span<const mps::MilleEntryPoint>
        {
            const auto& config = config_->detector.mille_config;
            const auto& detector = *detector_;
            if (evt.x.size() < static_cast<size_t>(config.min_hit_filter))
            {
                return {};
            }

            const auto res = MillePedeAdaptor::get_init_local_param(detector, evt, detector.get_params_vec_ref());
            if (not res)
            {
                return {};
            }
            const auto& loc_fit_res = res.value();
            const auto m_0 = loc_fit_res.slope;
            const auto sigma = std::abs(detector.get_module_width() * m_0);
            const auto n_points = evt.module_id.size();
            auto entry_span = get_view_of(n_points, entrypoints);

            for (auto [module_idx, x_meas, y_meas, entrypoint] :
                 std::ranges::views::zip(evt.module_id, evt.x, evt.y, entry_span))
            {
                const auto y_0 = (m_0 * x_meas) + loc_fit_res.offset;

                const auto full_sigma =
                    std::sqrt(sigma * sigma + loc_fit_res.slope_err * y_0 * loc_fit_res.slope_err * y_0 +
                              loc_fit_res.offset_err * loc_fit_res.offset_err);
                auto loc_derivs_inner = { static_cast<float>(x_meas), 1.0F };

                detector.get_mille_point(y_meas, y_0, module_idx, loc_derivs_inner, entrypoint, full_sigma);
            }
            return entry_span;
        }

        static auto get_view_of(std::size_t num, std::vector<mps::MilleEntryPoint>& entrypoints)
            -> std::span<mps::MilleEntryPoint>
        {
            if (num > entrypoints.size())
            {
                entrypoints.resize(num);
            }
            return std::span{ entrypoints | std::views::take(num) };
        }
    };

} // namespace mps
