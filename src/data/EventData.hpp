#pragma once

//#include <Rtypes.h>
#include <vector>

struct Data
{
    double theta{};
    double offset{};
    std::vector<double> x;
    std::vector<double> y;
    std::vector<double> module_id;

    //ClassDefNV(Data, 1);
};
