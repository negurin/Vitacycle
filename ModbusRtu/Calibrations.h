#pragma once

#include <iostream>
#include <vector>

class PiecewiseLinearCalibrator
{
public:
    PiecewiseLinearCalibrator(std::vector<double> xs, std::vector<double> ys);

    double Calibrate(double x) const;
    double Inverse(double y) const;

private:
    std::vector<double> xs_;
    std::vector<double> ys_;
};
