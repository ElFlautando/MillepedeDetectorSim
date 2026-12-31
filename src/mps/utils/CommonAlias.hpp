#pragma once

#include <map>
#include <string>
#include <utility>
#include <vector>

template <typename T>
using NamedVariable = std::pair<std::string, T>;

using ModuleValues = std::vector<double>;
using PerParamModuleValue = std::map<std::string_view, std::vector<double>>;
using PerParamModulePair = std::pair<PerParamModuleValue, PerParamModuleValue>;

using GlobalLabeledDerivatives = std::vector<std::pair<int, float>>;
using LocalDerivatives = std::vector<float>;

// using MinMaxPair = std::array<double, 2>;
struct MinMaxPair
{
    double min = 0.;
    double max = 0.;
};
