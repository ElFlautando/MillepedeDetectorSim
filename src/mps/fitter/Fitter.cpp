#include "Fitter.hpp"
#ifdef HAS_ROOT
#include <Fit/BinData.h>
#include <Fit/FitResult.h>
#include <Fit/Fitter.h>
#include <Fit/UnBinData.h>
#include <Math/WrappedMultiTF1.h>
#include <TH1.h>
#else
#include <gsl/gsl_errno.h>
#include <gsl/gsl_fit.h>
#endif
#include <cmath>
#include <optional>
#include <span>
#include <sys/types.h>

namespace mps
{
    // TODO : no need for x,y errs. just use UnBinData
    auto Fitter::fit(std::span<const double> data_x,
                     [[maybe_unused]] std::span<const double> errs_x,
                     std::span<const double> data_y,
                     [[maybe_unused]] std::span<const double> errs_y) -> std::optional<Result>
#ifdef HAS_ROOT
    {
        auto fitter = ROOT::Fit::Fitter{};

        const auto data_points = ROOT::Fit::BinData{
            static_cast<uint>(data_x.size()), data_x.data(), data_y.data(), errs_x.data(), errs_y.data()
        };

        // FIXME : remove magic number
        auto fitted_function = TF1{ "linear",
                                    [](const double* variables, const double* parameters)
                                    {
                                        auto x_val = variables[0];
                                        return (x_val * parameters[0]) + parameters[1];
                                    },
                                    0.0,
                                    120.,
                                    n_pars };

        auto wrapped_func =
            ROOT::Math::WrappedMultiTF1{ fitted_function, static_cast<unsigned int>(fitted_function.GetNpar()) };

        fitter.SetFunction(wrapped_func);
        fitter.Config().ParSettings(0).SetValue(1.);
        fitter.Config().ParSettings(1).SetValue(0.);
        fitter.Config().SetMinimizer("Linear");

        if (fitter.LinearFit(data_points))
        {
            const auto& res = fitter.Result();
            return Result{ .slope = res.Parameter(0),
                           .offset = res.Parameter(1),
                           .slope_err = res.CovMatrix(0, 0),
                           .offset_err = res.CovMatrix(1, 1),
                           .cov_var = res.CovMatrix(0, 1),
                           .chi2 = res.Chi2() };
        }

        return {};
    }
#else
    {
        auto result = Result{};
        auto co_variant = double{};
        auto status = gsl_fit_linear(data_x.data(),
                                     1,
                                     data_y.data(),
                                     1,
                                     data_x.size(),
                                     &result.offset,
                                     &result.slope,
                                     &result.offset_err,
                                     &co_variant,
                                     &result.slope_err,
                                     &result.chi2);
        if (status != GSL_SUCCESS)
        {
            return {};
        }
        result.offset_err = std::sqrt(result.offset_err);
        result.slope_err = std::sqrt(result.slope_err);
        return result;
    }
#endif
} // namespace mps
