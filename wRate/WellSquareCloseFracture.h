#pragma once
#include <memory>
#include <array>
#include <functional>

class WellSquareCloseFracture
{
public:
    WellSquareCloseFracture();

    void CalculateWellPressure();
    void CalculateGringarten();

    double q = 1.0 / 86400.0;
    double m = 0.15;
    double ct = 1e-10;
    double mu = 0.001;
    double k = 1000e-15;
    double h = 10;
    double B = 1.2;
    double xe = 500;
    double ye = 500;
    double xw = 250;
    double yw = 250;
    double xf = 150;
    double T = 8 * 86400;

    int NX = 1;
    int NY = 1;
    int NT = 1;

    double dx = 10.0;
    double dy = 10.0;

    std::unique_ptr<double[]> field_data = nullptr;
    std::unique_ptr<double[]> well_data = nullptr;

    std::array<double, 8> xexf =
    {
        1.0, 1.5, 2.0, 3.0, 5.0, 7.0, 10.0, 15.0
    };

    std::array<double, 40> tDA =
    {
        1.0e-4, 1.5e-4, 2.0e-4, 3.0e-4, 4.0e-4, 5.0e-4, 6.0e-4, 8.0e-4,
        1.0e-3, 1.5e-3, 2.0e-3, 3.0e-3, 4.0e-3, 5.0e-3, 6.0e-3, 8.0e-3,
        1.0e-2, 1.5e-2, 2.0e-2, 3.0e-2, 4.0e-2, 5.0e-2, 6.0e-2, 8.0e-2,
        1.0e-1, 1.5e-1, 2.0e-1, 3.0e-1, 4.0e-1, 5.0e-1, 6.0e-1, 8.0e-1,
        1.0e-0, 1.5e-0, 2.0e-0, 3.0e-0, 4.0e-0, 5.0e-0, 6.0e-0, 8.0e-0
    };

private:
    double Integrant(double x, double y, double t);
    double IntegrantGringarten(double tDA, double xfxe);
};

