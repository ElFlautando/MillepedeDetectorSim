#pragma once

#include <optional>
#include <span>

namespace mps
{
    class Fitter
    {
      public:
        struct Result
        {
            double slope{};
            double offset{};

            double slope_err{};
            double offset_err{};
            double cov_var{};

            double chi2;
        };

        Fitter() = default;
        static auto fit(std::span<const double> data_x,
                        std::span<const double> errs_x,
                        std::span<const double> data_y,
                        std::span<const double> errs_y) -> std::optional<Result>;

      private:
        static constexpr auto n_vars = 1;
        static constexpr auto n_pars = 2;
    };

} // namespace mps
