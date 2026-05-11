#include "MillePedeAdaptor.hpp"
#include "mps/fitter/Fitter.hpp"

namespace mps
{
    auto MillePedeAdaptor::fit_locals(const std::vector<double>& x_vals,
                                      const std::vector<double>& x_errs,
                                      const std::vector<double>& y_vals,
                                      const std::vector<double>& y_errs) -> std::optional<Fitter::Result>
    {
        return Fitter::fit(x_vals, x_errs, y_vals, y_errs);
    }

} // namespace mps
