#include "Fitter.hpp"
#include <Fit/BinData.h>
#include <Fit/FitResult.h>
#include <Fit/Fitter.h>
#include <Fit/UnBinData.h>
#include <Math/WrappedMultiTF1.h>
#include <TH1.h>
#include <optional>
#include <span>
#include <sys/types.h>

// TODO : no need for x,y errs. just use UnBinData
auto Fitter::fit(std::span<const double> data_x,
                 [[maybe_unused]] std::span<const double> errs_x,
                 std::span<const double> data_y,
                 [[maybe_unused]] std::span<const double> errs_y) -> std::optional<ROOT::Fit::FitResult>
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
                                    return x_val * parameters[0] + parameters[1];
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
        return fitter.Result();
    }

    return {};
}
