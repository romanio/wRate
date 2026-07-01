#pragma once
#include <functional>
#include <memory>
#include <vector>

class WellCloseFracture
{
public:
    
    void CalculateFieldPressure();
    void CalculateWellPressure();

    std::vector<double> well_t;
    std::vector<double> well_pw;
    std::unique_ptr<double[]> field_data = nullptr;

    double q = 1.0;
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

    double eta = 0;

private:
    double Integrant(double x, double y, double t);
};

