#include "Calibrations.h"

// xs — измеренные значения (вход), ys — эталонные (выход)
PiecewiseLinearCalibrator::PiecewiseLinearCalibrator(std::vector<double> xs, std::vector<double> ys) : xs_(std::move(xs)), ys_(std::move(ys))
{
    if (xs_.size() != ys_.size() || xs_.size() < 2)
        throw std::invalid_argument("xs и ys должны быть одинакового размера >= 2");

    for (size_t i = 1; i < xs_.size(); ++i)
    {
        if (xs_[i] <= xs_[i - 1])
            throw std::invalid_argument("xs должны строго возрастать");
    }
}

// Прямая калибровка: x -> y
double PiecewiseLinearCalibrator::Calibrate(double x) const
{
    // Экстраполяция влево по первому отрезку
    if (x <= xs_.front())
    {
        double t = (x - xs_[0]) / (xs_[1] - xs_[0]);
        return ys_[0] + t * (ys_[1] - ys_[0]);
    }

    // Экстраполяция вправо по последнему отрезку
    if (x >= xs_.back())
    {
        size_t n = xs_.size();
        double t = (x - xs_[n - 2]) / (xs_[n - 1] - xs_[n - 2]);
        return ys_[n - 2] + t * (ys_[n - 1] - ys_[n - 2]);
    }

    // Поиск интервала [xs_[i], xs_[i+1]], в который попадает x
    auto it = std::lower_bound(xs_.begin(), xs_.end(), x);
    size_t i = std::distance(xs_.begin(), it) - 1;

    double t = (x - xs_[i]) / (xs_[i + 1] - xs_[i]);
    return ys_[i] + t * (ys_[i + 1] - ys_[i]);
}

// Обратная калибровка: y -> x (если ys монотонны)
double PiecewiseLinearCalibrator::Inverse(double y) const
{
    if (y <= ys_.front())
    {
        double t = (y - ys_[0]) / (ys_[1] - ys_[0]);
        return xs_[0] + t * (xs_[1] - xs_[0]);
    }

    if (y >= ys_.back())
    {
        size_t n = ys_.size();
        double t = (y - ys_[n - 2]) / (ys_[n - 1] - ys_[n - 2]);
        return xs_[n - 2] + t * (xs_[n - 1] - xs_[n - 2]);
    }

    auto it = std::lower_bound(ys_.begin(), ys_.end(), y);
    size_t i = std::distance(ys_.begin(), it) - 1;

    double t = (y - ys_[i]) / (ys_[i + 1] - ys_[i]);
    return xs_[i] + t * (xs_[i + 1] - xs_[i]);
}
