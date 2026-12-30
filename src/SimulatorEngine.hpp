#include "centipede/centipede.hpp"
#include <concepts>
#include <cstddef>
#include <format>
#include <glaze/core/opts.hpp>
#include <glaze/json/write.hpp>
#include <map>
#include <mps/MPS.hpp>
#include <ranges>
#include <spdlog/spdlog.h>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace mps
{
    class Generator
    {
      public:
        struct Config
        {
            bool has_json_output = false;
            FileType output_format = FileType::binary;
            std::string_view par_filename;
            std::string_view output_data_filename;
            std::size_t n_events = 0;
        };

        struct Pars
        {
            // std::map<std::string, std::vector<double>> init_pars;
            std::map<std::string, std::vector<double>> true_pars;
        };

        explicit Generator(const Config& config, const mps::MPSConfig& mps_config)
            : config_{ config }
        {
            switch (config.output_format)
            {
                using enum FileType;
                case proto:
                {
                    const auto filename = std::format("{}.proto", config.output_data_filename);
                    const auto n_global_pars =
                        mps_config.detector.spec.num_modules * mps_config.detector.spec.parameter_names.size();
                    spdlog::info("Set up proto writer with output file {:?}", filename);
                    auto fixed_parameter = std::vector<uint64_t>{};
                    for (const auto& [idx, par] :
                         std::views::zip(std::views::iota(0UZ), mps_config.detector.mille_config.fixed_parameters))
                    {
                        std::ranges::copy(
                            par.second |
                                std::views::transform([idx, &mps_config](auto p_idx) -> std::uint64_t
                                                      { return idx * mps_config.detector.spec.num_modules + p_idx; }),
                            std::back_inserter(fixed_parameter));
                    }

                    binary_writer_.emplace<centipede::writer::Proto>(centipede::writer::Proto::Config{
                        .out_filename = filename,
                        .num_of_globals = n_global_pars,
                        .fixed_global_ids = fixed_parameter,
                    });
                    break;
                }
                case binary:
                {
                    const auto filename = std::format("{}.bin", config.output_data_filename);
                    spdlog::info("Set up binary writer with output file {:?}", filename);
                    binary_writer_.emplace<centipede::writer::Binary>(
                        centipede::writer::Binary::Config{ .out_filename = filename });
                    break;
                }
                case none:
                default:
                {
                }
            }
        }

        auto init(auto& mps) -> centipede::VoidError
        {
            pars_.true_pars = mps.get_true_pars_t();
            // pars_.init_pars = mps.get_init_pars_t();

            auto is_ok = binary_writer_.visit(
                []<typename T>(T& writer) -> centipede::VoidError
                {
                    if constexpr (not std::same_as<T, std::monostate>)
                    {
                        return writer.init();
                    }
                    return {};
                });

            if (not is_ok)
            {
                return is_ok;
            }
            return {};
        }

        void generate_entry(auto& mps,
                            centipede::EntryPoint<>& entry_point_input,
                            const mps::MPSConfig& config,
                            auto callback,
                            bool write_to_writer = true)
        {
            auto entry_span = mps.generate_one_entry_data();

            const auto& data = mps.get_event_data();
            if (data.size() < config.detector.spec.num_modules / 2)
            {
                return;
            }

            for (const auto& entrypoint : entry_span)
            {
                entry_point_input.reset();
                entry_point_input = entrypoint;
                spdlog::trace("entrypoint: {}", entry_point_input);

                if (write_to_writer)
                {
                    // [[maybe_unused]] auto is_ok = binary_writer_.add_entrypoint(entry_point_input);
                    [[maybe_unused]] auto is_ok = binary_writer_.visit(
                        [&entry_point_input]<typename T>(T& writer) -> centipede::VoidError
                        {
                            if constexpr (not std::same_as<T, std::monostate>)
                            {
                                return writer.add_entrypoint(entry_point_input);
                            }
                            return {};
                        });
                }
                callback(entrypoint);
            }

            [[maybe_unused]] auto is_ok = binary_writer_.visit(
                []<typename T>(T& writer) -> centipede::ResultError<std::size_t>
                {
                    if constexpr (not std::same_as<T, std::monostate>)
                    {
                        return writer.write_current_entry();
                    }
                    return 0;
                });
        }

        void generate(auto& mps, const mps::MPSConfig& config)
        {
            auto entry_point_input = centipede::EntryPoint{};
            spdlog::info("Starting generating simulation data of {} events.", config_.n_events);

            for (auto _ : std::views::iota(0UZ, config_.n_events))
            {
                generate_entry(mps, entry_point_input, config, [](const centipede::EntryPoint<>&) -> void {});
            }
            // save_pars_to_file(pars_, config_.par_filename);
            save_pars_to_file(mps.create_true_t_global_idx_map(), config_.par_filename);
        }

      private:
        Config config_;
        Pars pars_;
        using OutputTypes = std::variant<std::monostate, centipede::writer::Binary, centipede::writer::Proto>;
        OutputTypes binary_writer_;

        template <typename T>
        void save_pars_to_file(const T& data, std::string_view filename)
        {
            [[maybe_unused]] auto has_error =
                glz::write_file_json<glz::opts{ .prettify = true }>(data, filename, std::string{});
        }
    };

} // namespace mps
