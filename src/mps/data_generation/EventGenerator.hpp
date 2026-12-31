#pragma once

#include "mps/data/EventData.hpp"
#include "mps/data_generation/DataWriter.hpp"
#include "mps/detectors/DetectorConcept.hpp"
#include "mps/json/ConfigStructure.hpp"
#include "mps/utils/RandomGenerator.hpp"
#include <cmath>
#include <ranges>

namespace mps::EventGenerator
{
    template <DetectorConcept T>
    auto fill_event(Data& data, const T& detector, auto module_height, const auto detector_length, double dist_mix)
        -> bool
    {
        // auto theta_offset = RandomGenerator::sample_cos_sq();
        auto theta_offset = RandomGenerator::sample_cos_sq_uni_mix(dist_mix);

        const auto num_modules = detector.get_num_modules();

        data.points.clear();
        data.points.reserve(num_modules);

        data.theta = theta_offset + M_PI_2;

        const auto slope = std::tan(data.theta);

        // Calculate offset b , so that track always lies inside the detector.
        // Detector y-position centered around 0
        module_height /= 2;
        const auto slope_dx = slope * detector_length;
        const auto c_min = -module_height - std::fmax(0.0, slope_dx);
        const auto c_max = module_height - std::fmin(0.0, slope_dx);

        data.offset = RandomGenerator::sample_uniform(c_min, c_max);

        for (const auto module_idx : std::views::iota(0, static_cast<int>(num_modules)))
        {
            const auto x_evt_pos = detector.x_response(module_idx);
            const auto y_real = (slope * x_evt_pos) + data.offset;
            const auto y_meas = detector.smear_meas(detector.y_response(module_idx, y_real));

            // Save data point only if it event was captured inside detector
            if ((-module_height <= y_real) && (y_real <= module_height))
            {
                auto& point = data.points.emplace_back();
                point.x = detector.get_module_position(module_idx);
                point.x_err = detector.get_module_width() / std::sqrt(12);
                point.y = y_meas;
                point.y_err = detector.get_module_meas_std();
                point.module_id = module_idx;
            }
        }
        return true;
    }

#ifdef HAS_CLI
    void event_fill_loop(const DetectorConcept auto& detector,
                         int num_events,
                         double dist_mix,
                         const DetectorSpec& spec,
                         DataWriter& writer)
    {
        Data& event = writer.get_event_ptr();

        const auto detector_width = spec.module_spacing * detector.get_num_modules();

        for ([[maybe_unused]] auto idx : std::views::iota(0, num_events))
        {
            const auto is_succesfull_event =
                EventGenerator::fill_event(event, detector, spec.module_height, detector_width, dist_mix);

            if (is_succesfull_event)
            {
                writer.write();
            }
        }
    }
#endif
} // namespace mps::EventGenerator
