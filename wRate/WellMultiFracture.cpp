#include "WellMultiFracture.h"
#include "math_function.h"
#include <vector>
#include <QDebug>

double WellMultiFracture::Integrant(double eta, double xw, double yw, double t, const Fracture& f)
{
    const double sq = sqrt(eta * t);
    const double p_coeff = (1.0 / (4.0 * sq * sqrt(PI)));
    double p = p_coeff * (erf((f.xf * 0.5 + (yw - f.yw)) / (2 * sq)) + erf((f.xf * 0.5 - (yw - f.yw)) / (2 * sq)))* exp(-(xw - f.xw) * (xw - f.xw) / (4 * eta * t));
    return p;
}


WellMultiFracture::WellMultiFracture()
{
    fractures.clear();

    fractures.emplace_back(Fracture{ 100.0, 100.0, 70 });
    fractures.emplace_back(Fracture{ 100.0, 150.0, 50.0 });
    fractures.emplace_back(Fracture{ 100.0, 300.0, 20 });

    pD.clear();

    const size_t N = fractures.size();

    double eta = k / (m * mu * ct);
    const double common_multiplier = B / (h * m * ct * 1e5);
    const double time_dimension = (fractures[0].xf * fractures[0].xf) / (4 * eta);

    Matrix augmentedMatrix(N + 1, QVector<double>(N + 2, 0.0)); // (rows, cols)

    for (int it = 1; it < tD.size(); ++it)
    {
        for (size_t i = 0; i < N; ++i)
        {
            for (size_t j = 0; j < N; ++j)
            {
                auto fa = [=](double t) {return Integrant(eta, fractures[i].xw, fractures[i].yw, t, fractures[j]); };
                double integrant = IntegrationRomberg(fa, tD[it - 1] * time_dimension, tD[it] * time_dimension, 20, 1e-6) * common_multiplier;
                augmentedMatrix[i][j] += integrant / fractures[j].xf;
            }
        }
        
        for (size_t i = 0; i < N; ++i)
        {
            augmentedMatrix[i][N] = -1;
            augmentedMatrix[N][i] = +1;
            augmentedMatrix[i][N+1] = 0;
        }

        augmentedMatrix[N][N] = 0;
        augmentedMatrix[N][N + 1] = q;

        QVector<double> solution;
        //printMatrix(augmentedMatrix);
        
        gaussianElimination(augmentedMatrix, solution);
                
        qDebug() << solution[2];// << "  " << solution[1] << "  " << solution[2] << "  " << solution[3];

        //qDebug() << time_dimension * tD[it];
        //solution[2];// << "  " << solution[1] << "  " << solution[2] << "  " << solution[3];
    }
}