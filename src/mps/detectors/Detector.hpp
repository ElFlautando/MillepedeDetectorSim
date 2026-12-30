#pragma once

#include "mps/detector_utils/DetectorTypes.hpp"
#include "mps/json/ConfigStructure.hpp"
#include "mps/json/RuntimeStructs.hpp"
#include "mps/utils/CommonAlias.hpp"
#include <cassert>
#include <cstddef>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

constexpr auto DEFAULT_NUM_MODULES = 10;
constexpr auto DEFAULT_NUM_PARAMS = 0;
constexpr auto DEFAULT_MODULE_SPACING = 0.05F;
constexpr auto DEFAULT_MODULE_WIDTH = 0.05F;

namespace mps
{
    class Detector
    {
      public:
        struct Metadata
        {
            std::string name;
            std::vector<std::string> param_names;
        };

        Detector() = default;

        explicit Detector(const DetectorSpec& spec, size_t num_params);
        Detector(const DetectorSpec& spec, const ParamData& state, size_t num_params);

        auto init(const std::map<std::string, MinMaxPair>& param_ranges, const std::map<std::string, double>& stddevs)
            -> void;

        [[nodiscard]] auto get_num_modules() const -> size_t
        {
            return num_modules_;
        }
        [[nodiscard]] auto get_num_params() const -> size_t
        {
            return num_params_;
        }
        [[nodiscard]] auto get_module_spacing() const -> double
        {
            return module_spacing_;
        }
        [[nodiscard]] auto get_module_width() const -> double
        {
            return module_width_;
        }
        [[nodiscard]] auto get_module_position(size_t module_idx) const -> double;
        [[nodiscard]] auto x_response(size_t module_idx) const -> double;
        [[nodiscard]] auto get_detector_state() const -> ParamData;
        [[nodiscard]] auto get_param_stddev_pair() const
        {
            return PerParamModulePair{ params_vec_, stddev_vec_ };
        }
        [[nodiscard]] auto get_params_vec_ref() const -> const PerParamModuleValue&
        {
            return params_vec_;
        };

        [[nodiscard]] auto get_params_vec_ref(std::size_t idx) const -> const std::vector<double>&
        {
            assert(idx < metadata_.param_names.size());
            return params_vec_.at(metadata_.param_names[idx]);
        };

        [[nodiscard]] auto get_stddev_vec_ref() const -> const PerParamModuleValue&
        {
            return stddev_vec_;
        };

        [[nodiscard]] auto get_stddev_vec_ref(std::size_t idx) const -> const std::vector<double>&
        {
            assert(idx < metadata_.param_names.size());
            return stddev_vec_.at(metadata_.param_names[idx]);
        };

        [[nodiscard]] auto get_metadata() const -> const Metadata&
        {
            return metadata_;
        };
        [[nodiscard]] auto get_name() const -> std::string_view
        {
            return metadata_.name;
        };
        [[nodiscard]] auto get_param_names() const -> const std::vector<std::string>&
        {
            return metadata_.param_names;
        };

        auto set_name(const auto& name)
        {
            metadata_.name = name;
        }
        auto set_param_names(const auto& names)
        {
            metadata_.param_names = names;
        }
        auto set_metadata(const Metadata& metadata)
        {
            metadata_ = metadata;
        }
        auto set_num_modules(auto num_modules) -> void
        {
            num_modules_ = static_cast<size_t>(num_modules);
        };
        auto set_module_width(auto module_width) -> void
        {
            module_width_ = module_width;
        }
        auto set_module_spacing(auto module_spacing) -> void
        {
            module_spacing_ = module_spacing;
        }

        // NOTE: Should override this function from derived detectors.
        static auto get_global_idx(std::string_view /*par_name*/, std::size_t /*module_id*/) -> std::size_t
        {
            return 0;
        }

        auto create_transformed_true_map(this auto&& self) -> auto
        {
            using ParIdx = std::size_t;
            using ParValue = std::array<double, 2>;
            using ParEntry = std::pair<ParIdx, ParValue>;
            using ParMap = std::map<ParIdx, ParValue>;
            const auto [pars, par_errs] = self.get_transformed_parameters();
            return pars |
                   std::views::transform(
                       [&par_errs, &self](const auto& name_values) -> auto
                       {
                           const auto& [name, values] = name_values;
                           const auto& errs = par_errs.at(name);
                           return std::views::zip_transform(
                                      [&self, &name](auto par_idx, auto value, auto err) -> auto
                                      {
                                          return ParEntry{
                                              self.get_global_idx(name, par_idx),
                                              ParValue{ value, err },
                                          };
                                      },
                                      std::views::iota(0UZ),
                                      values,
                                      errs) |
                                  std::ranges::to<std::vector<ParEntry>>();
                       }) |
                   std::views::join | std::ranges::to<ParMap>();
        }

      private:
        size_t num_modules_{ DEFAULT_NUM_MODULES };
        size_t num_params_{ DEFAULT_NUM_PARAMS };
        double module_spacing_{ DEFAULT_MODULE_SPACING };
        double module_width_{ DEFAULT_MODULE_WIDTH };
        Metadata metadata_{};

#ifdef HAS_CLI
        DetectorType detector_type_{ DetectorType::simple };
#endif

        // Outer vector is parameter type , inner vector is module
        PerParamModuleValue params_vec_;
        PerParamModuleValue stddev_vec_;
    };
} // namespace mps
