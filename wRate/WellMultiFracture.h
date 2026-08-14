#pragma once

#include <vector>
#include <array>

 struct Fracture
{
	double xw;
	double yw;
	double yf;
};

class WellMultiFracture
{
public:
	WellMultiFracture();
	std::vector<Fracture> fractures;

    double q = 100.0 / 86400.0;
    double m = 0.15;
    double ct = 1.01e-09;  
    double mu = 0.328 * 0.001;
    double k = 1 * 0.986923 * 1e-15;
    double h = 8.5;
    double B = 1.019;
    double pi = 500 * 1e5;


    std::array<double, 49> tD =
    {
        0.00,
        1.0e-2, 1.5e-2, 2.0e-2, 3.0e-2, 4.0e-2, 5.0e-2, 6.0e-2, 8.0e-2,
        1.0e-1, 1.5e-1, 2.0e-1, 3.0e-1, 4.0e-1, 5.0e-1, 6.0e-1, 8.0e-1,
        1.0e-0, 1.5e-0, 2.0e-0, 3.0e-0, 4.0e-0, 5.0e-0, 6.0e-0, 8.0e-0,
        1.0e+1, 1.5e+1, 2.0e+1, 3.0e+1, 4.0e+1, 5.0e+1, 6.0e+1, 8.0e+1,
        1.0e+2, 1.5e+2, 2.0e+2, 3.0e+2, 4.0e+2, 5.0e+2, 6.0e+2, 8.0e+2,
        1.0e+3, 1.5e+3, 2.0e+3, 3.0e+3, 4.0e+3, 5.0e+3, 6.0e+3, 8.0e+3
    };


private:
    double Integrant(double eta, double xw, double yw, double t, const Fracture& f);
};

