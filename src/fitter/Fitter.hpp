#pragma once

#include <Fit/FitResult.h>
#include <Fit/Fitter.h>
#include <optional>
#include <span>

class Fitter
{
    static constexpr auto n_vars = 1;
    static constexpr auto n_pars = 2;

  public:
    Fitter() = default;
    auto fit(std::span<const double> data_x,
             std::span<const double> errs_x,
             std::span<const double> data_y,
             std::span<const double> errs_y) -> std::optional<ROOT::Fit::FitResult>;
};
