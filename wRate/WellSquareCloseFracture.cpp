#include "WellSquareCloseFracture.h"
#include <vector>
#include <cmath>
#include <functional>
#include <qdebug.h>

#include "math_function.h"

// Limited reservoir uniform fracture

double WellSquareCloseFracture::Integrant(double x, double y, double t)
{
    double eta = k * 0.986923e-15 / (m * mu * 1e-3 * ct * 1e-10);
    double S1 = 0;
    double S2 = 0;

    for (int n = 1; n < 600; ++n)
    {
        S1 = S1 + (1.0 / n) * exp(-1 * n * n * PI * PI * eta * t / (xe * xe)) * sin(n * PI * xf / (2.0 * xe)) * cos(n * PI * xw / xe) * cos(n * PI * x / xe);
        S2 = S2 + exp(-1 * n * n * PI * PI * eta * t / (ye * ye)) * cos(n * PI * yw / ye) * cos(n * PI * y / ye);
    }
    return (q * B / (m * ct * 1e-10 * 86400 * h * xf)) * (xf / (xe * ye)) * (1.0 + 4.0 * xe * S1 / (PI * xf)) * (1.0 + 2.0 * S2) /1e5;
}

// Limited reservoir uniform fracture pwd - tDA

double WellSquareCloseFracture::IntegrantGringarten(double tDA, double xfxe)
{
    double S1 = 0;
    double S2 = 0;
    double ex = 0;

    for (int n = 1; n < 600; ++n)
    {
        ex = exp(-4 * n * n * PI * PI * tDA);

        S1 = S1 + (1.0 / (double)(n * PI * xfxe)) * ex * sin(n * PI * xfxe) * cos(0 * n * PI * xfxe);
        S2 = S2 + ex;
    }
    
    return (1.0 + 2.0 * S2) * (1.0 + 2.0 * S1);
}


WellSquareCloseFracture::WellSquareCloseFracture()
{
    well_data = std::make_unique<double[]>(tDA.size() * xexf.size());
}


void WellSquareCloseFracture::CalculateGringarten()
{
    for (int it = 0; it < xexf.size(); ++it)
    {
        auto func = [=](double tDA) {return IntegrantGringarten(tDA, 1.0 / xexf[it]);};
        well_data[0 + 40 * it] = 2 * PI * IntegrationRomberg(func, 0, tDA[0], 10, 1e-6);

        for (int iw = 1; iw < tDA.size(); ++iw)
        {
            well_data[iw + 40 * it] = 
                well_data[iw - 1 + 40 * it] + 2 * PI * IntegrationRomberg(func, tDA[iw - 1], tDA[iw], 5, 1e-6);
        }
    }
}

void WellSquareCloseFracture::CalculateWellPressure()
{
    NT = static_cast<int>(T * 86400 / 1000.0) + 1;
    well_data = std::make_unique<double[]>(NT);

    double dt = 1000;
    double t = dt;
    int index = 0;

    while (t <= (T * 86400))
    {
        well_data[index] = well_data[index++] + Integrant(xw, yw, t - dt / 2.0) * dt;
        t = t + dt;
    }
}

