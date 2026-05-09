#pragma once

#include <array>
#include <string>
#include <utility>
#include <vector>

using ModuleValues = std::vector<double>;
using PerParamModuleValue = std::vector<std::vector<double>>;
using PerParamModulePair = std::pair<PerParamModuleValue, PerParamModuleValue>;

using GlobalLabeledDerivatives = std::vector<std::pair<int, float>>;
using LocalDerivatives = std::vector<float>;

using MinMaxPair = std::array<double, 2>;
template <typename T>
using NamedVariable = std::pair<std::string, T>;
