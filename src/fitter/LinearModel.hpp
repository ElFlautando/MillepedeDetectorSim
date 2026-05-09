#pragma once

class LinearModel
{
  public:
    auto Evaluate(double* variables, const double* parameters) -> double
    {
        auto x_val = variables[0];
        return x_val * parameters[0] + parameters[1];
    }
};
