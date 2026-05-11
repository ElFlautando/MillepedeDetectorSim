
// unclean solution
#include "mps/utils/DataUtils.hpp"
#include "mps/utils/CommonAlias.hpp"
#include <algorithm>
#include <functional>
#include <iterator>
#include <ranges>
#include <utility>

PerParamModulePair DataUtils::add(const PerParamModulePair& lhs, const PerParamModulePair& rhs)
{

    auto result = PerParamModulePair{};
    result.second = lhs.second;
    result.first.resize(lhs.first.size());
    for (auto&& [param_type_vals_lhs, param_type_vals_rhs, param_type_res] :
         std::ranges::views::zip(lhs.first, rhs.first, result.first))
    {
        param_type_res.reserve(param_type_vals_lhs.size());
        std::ranges::transform(
            param_type_vals_lhs, param_type_vals_rhs, std::back_inserter(param_type_res), std::plus<double>{});
    }
    return result;
}

PerParamModulePair DataUtils::sub(const PerParamModulePair& lhs, const PerParamModulePair& rhs)
{

    auto result = PerParamModulePair{};
    result.second = lhs.second;
    result.first.resize(lhs.first.size());
    for (auto&& [param_type_vals_lhs, param_type_vals_rhs, param_type_res] :
         std::ranges::views::zip(lhs.first, rhs.first, result.first))
    {
        param_type_res.reserve(param_type_vals_lhs.size());
        std::ranges::transform(
            param_type_vals_lhs, param_type_vals_rhs, std::back_inserter(param_type_res), std::minus<double>{});
    }
    return result;
}
