#include "WellCloseFracture.h"
#include "math_function.h"
#include <QDebug>

double WellCloseFracture::Integrant(double x, double y, double t)
{
    double S1 = 0;
    double S2 = 0;

    for (int n = 1; n < 100; ++n)
    {
        S1 = S1 + (1.0 / n) * exp(-1 * n * n * PI * PI * eta * t / (xe * xe)) * sin(n * PI * xf / (2.0 * xe)) * cos(n * PI * xw / xe) * cos(n * PI * x / xe);
        S2 = S2 + exp(-1 * n * n * PI * PI * eta * t / (ye * ye)) * cos(n * PI * yw / ye) * cos(n * PI * y / ye);
    }
    return (q * B / (m * ct * 1e-10 * 86400 * h * xf)) * (xf / (xe * ye)) * (1.0 + 4.0 * xe * S1 / (PI * xf)) * (1.0 + 2.0 * S2) / 1e5;
}

void WellCloseFracture::CalculateWellPressure()
{
    well_pw.clear();
    well_t.clear();

    double dt = 1000;
    double t = dt;
    double pw = 0;

    well_pw.push_back(0.0);
    well_t.push_back(0.0);
    
    auto func = [=](double t) {return Integrant(xw, yw, t);};
    eta = k * 0.986923e-15 / (m * mu * 1e-3 * ct * 1e-10);

    qDebug() << func(1000);

    while (t <= (T * 86400))
    {
        well_t.push_back(t);
        pw = pw + IntegrationRomberg(func, t - dt, t, 5, 1e-6);
        well_pw.push_back(pw);
        t = t + dt;
    }
}



void WellCloseFracture::CalculateFieldPressure()
{
    NX = static_cast<int>(xe / dx);
    NY = static_cast<int>(ye / dy);

    field_data = std::make_unique<double[]>(NX * NY);
    
    eta = k * 0.986923e-15 / (m * mu * 1e-3 * ct * 1e-10);

    double dt = 1000;
    double t = dt;

    while (t <= (T * 86400))
    {
        for (int ix = 0; ix < NX; ++ix)
        {
            for (int iy = 0; iy < NY; ++iy)
            {
                const double x = dx * ix;
                const double y = dy * iy;
                
                field_data[iy * NX + ix] = field_data[iy * NX + ix] + IntegrationRomberg([=](double t) {return Integrant(x, y, t);}, t - dt, t, 5, 1e-6);;
            }
        }
        t = t + dt;
    }
}