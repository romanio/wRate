#pragma once
#include <array>
#include <functional>
#include <memory>
#include <vector>


class WellFracture
{
public:
	void CalculateWellPressure();

    std::vector<double> pD;
    std::array<double, 48> tD =
    {
        1.0e-2, 1.5e-2, 2.0e-2, 3.0e-2, 4.0e-2, 5.0e-2, 6.0e-2, 8.0e-2,
        1.0e-1, 1.5e-1, 2.0e-1, 3.0e-1, 4.0e-1, 5.0e-1, 6.0e-1, 8.0e-1,
        1.0e-0, 1.5e-0, 2.0e-0, 3.0e-0, 4.0e-0, 5.0e-0, 6.0e-0, 8.0e-0,
        1.0e+1, 1.5e+1, 2.0e+1, 3.0e+1, 4.0e+1, 5.0e+1, 6.0e+1, 8.0e+1,
        1.0e+2, 1.5e+2, 2.0e+2, 3.0e+2, 4.0e+2, 5.0e+2, 6.0e+2, 8.0e+2,
        1.0e+3, 1.5e+3, 2.0e+3, 3.0e+3, 4.0e+3, 5.0e+3, 6.0e+3, 8.0e+3
    };
private:
    double Integrant(double xD, double yD, double tD);
};

