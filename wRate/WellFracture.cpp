#include "WellFracture.h"
#include "math_function.h"
#include <cmath>
#include <QDebug>

double WellFracture::Integrant(double xD, double yD, double tD)
{
	double sqtd = sqrt(tD);
	return (sqrt(PI)/ (4 * sqtd)) * (erf((1 + xD) / (2 * sqtd)) + erf((1 - xD) / (2 * sqtd))) * exp(- yD * yD / (4 * tD));
}


void WellFracture::CalculateWellPressure()
{
    pD.clear();

    auto func = [=](double tD) {return Integrant(0, 0, tD);};
    double pw = IntegrationRomberg(func, 1e-10, tD[0], 20, 1e-6);
    pD.push_back(pw);

    for (int it = 1; it < tD.size(); ++it)
    {
        pw = pw + IntegrationRomberg(func, tD[it - 1], tD[it], 12, 1e-6);
        pD.push_back(pw);
    }
}