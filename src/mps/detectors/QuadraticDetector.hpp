#pragma once
#include "mps/data/EventData.hpp"
#include "mps/detector_utils/DetectorTypes.hpp"
#include "mps/detectors/Detector.hpp"
#include "mps/json/ConfigStructure.hpp"
#include "mps/json/RuntimeStructs.hpp"
#include "mps/utils/CommonAlias.hpp"
#include <centipede/centipede.hpp>
#include <cstddef>

namespace mps
{
    namespace QuadraticDetDefaults
    {
        constexpr auto DEFAULT_PARAM_STDDEV = 1.0;
        constexpr auto DETECTOR_TYPE = DetectorType::sinusoidal;
        constexpr auto NUM_PARAMS = 3;
    } // namespace QuadraticDetDefaults

    class QuadraticDetector : public Detector
    {
      public:
        static constexpr std::array<std::string_view, 2> par_names{ "a", "b" };
        // construct detector without prior state
        explicit QuadraticDetector(const DetectorSpec& spec)

            : Detector{ spec, QuadraticDetDefaults::NUM_PARAMS }
        {
        }

        // rebuild detector from state
        explicit QuadraticDetector(const DetectorSpec& spec, const ParamData& state)
            : Detector{ spec, state, QuadraticDetDefaults::NUM_PARAMS }
        {
        }

        [[nodiscard]] auto y_response(size_t module_idx, double y_real) const -> double;
        [[nodiscard]] auto y_response_smeared(size_t module_idx, double y_real) const -> double;

        void get_mille_point(const ModuleData& module_data,
                             centipede::EntryPoint<>& entrypoint,
                             [[maybe_unused]] double sigma) const;

        [[nodiscard]] auto get_local_fit_y(double y_meas, const ModuleValues& param_init_vals) const -> double;
    };
} // namespace mps
