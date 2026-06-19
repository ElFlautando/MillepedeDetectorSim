
// unclean solution
#include "mps/utils/DataUtils.hpp"
#include "mps/utils/CommonAlias.hpp"
#include <algorithm>
#include <functional>
#include <iterator>
#include <ranges>
#include <utility>

namespace
{
    template <typename BinaryOp>
    auto calculate(const PerParamModulePair& lhs, const PerParamModulePair& rhs, BinaryOp binary_op)
        -> PerParamModulePair
    {
        auto result = PerParamModulePair{};
        result.second = lhs.second;

        for (const auto& par_name : lhs.first | std::views::keys)
        {
            auto& par_results = result.first.try_emplace(par_name).first->second;
            par_results.reserve(lhs.first.at(par_name).size());
            std::ranges::transform(
                lhs.first.at(par_name), rhs.first.at(par_name), std::back_inserter(par_results), binary_op);
        }
        return result;
    }

} // namespace

auto DataUtils::add(const PerParamModulePair& lhs, const PerParamModulePair& rhs) -> PerParamModulePair
{
    return calculate(lhs, rhs, std::plus<double>{});
}

auto DataUtils::sub(const PerParamModulePair& lhs, const PerParamModulePair& rhs) -> PerParamModulePair
{
    return calculate(lhs, rhs, std::minus<double>{});
}
