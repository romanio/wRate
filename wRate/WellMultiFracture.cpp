#include "WellMultiFracture.h"
#include "math_function.h"
#include <vector>
#include <QDebug>

double WellMultiFracture::Integrant(double eta, double xw, double yw, double t, const Fracture& f)
{
    const double sq = sqrt(eta * t);
    double p = (1.0 / (4.0 * sq * sqrt(PI))) * (erf((f.yf * 0.5 + (yw - f.yw)) / (2 * sq)) + erf((f.yf * 0.5 - (yw - f.yw)) / (2 * sq)))* exp(-(xw - f.xw) * (xw - f.xw) / (4 * eta * t));
    return p;
}


WellMultiFracture::WellMultiFracture()
{
    fractures.clear();

    fractures.emplace_back(Fracture{ 100.0, 100.0, 70 });
    fractures.emplace_back(Fracture{ 100.0, 150.0, 50.0 });
    fractures.emplace_back(Fracture{ 100.0, 300.0, 20 });

    const size_t N = fractures.size();

    Matrix fdp(N, QVector<double>(tD.size(), 0.0));
    Matrix frates(N, QVector<double>(tD.size(), 0.0));

    double eta = k / (m * mu * ct);
    const double common_multiplier = B / (h * m * ct * 1e5);
    const double time_dimension = (fractures[0].yf * fractures[0].yf) / (4 * eta);

    Matrix matrix(N + 1, QVector<double>(N + 2, 0.0)); // (rows, cols)
    Matrix tmatrix(N + 1, QVector<double>(N + 2, 0.0)); // (rows, cols)

    int tindex = 1; // Next time index

    while (tindex < tD.size())
    {
        // Коэффициенты матрицы для интервала времени {tindex - 1; tindex}

        for (size_t i = 0; i < N; ++i)
        {
            for (size_t j = 0; j < N; ++j)
            {
                auto fa = [=](double t) {return Integrant(eta, fractures[i].xw, fractures[i].yw, t, fractures[j]); };
                double integrant = IntegrationRomberg(fa, (tD[tindex - 1] - tD[tindex - 1]) * time_dimension, (tD[tindex] - tD[tindex - 1]) * time_dimension, 20, 1e-6) * common_multiplier;
                matrix[i][j] = integrant / fractures[j].yf;
            }
        }

        QVector<double> solution;

        for (size_t i = 0; i < N; ++i)
        {
            matrix[i][N] = 1.0;
            matrix[N][i] = 1.0;
            matrix[i][N + 1] = pi - fdp[i][tindex];
        }

        matrix[N][N] = 0;
        matrix[N][N + 1] = 0; // dQ = 0

        if (tindex == 1) matrix[N][N + 1] = q;

        gaussianElimination(matrix, solution);
        
        // Дебиты и перепады давления

        for (int iw = 0; iw < N; ++iw)
        {
            frates[iw][tindex] = frates[iw][tindex - 1] + solution[iw];
            fdp[iw][tindex] = pi - solution[N];
        }

        // Распространить волну давления от дельта q во времени

        for (size_t i = 0; i < N; ++i)
        {
            for (size_t j = 0; j < N; ++j)
            {
                tmatrix[i][j] = 0;
            }
        }

        for (int it = tindex; it < tD.size(); ++it)
        {
            // Коэффициенты меняются каждый временной шаг, начиная c {tindex}

            for (size_t i = 0; i < N; ++i)
            {
                for (size_t j = 0; j < N; ++j)
                {
                    auto fa = [=](double t) {return Integrant(eta, fractures[i].xw, fractures[i].yw, t, fractures[j]); };
                    double integrant = IntegrationRomberg(fa, (tD[it - 1] - tD[tindex - 1]) * time_dimension, (tD[it] - tD[tindex - 1]) * time_dimension, 20, 1e-6) * common_multiplier;
                    tmatrix[i][j] += integrant / fractures[j].yf;
                }
            }

            if (it > tindex)
            {
                for (size_t i = 0; i < N; ++i)
                {
                    double dp = 0;

                    for (size_t j = 0; j < N; ++j)
                    {
                        double dq = frates[j][tindex] - frates[j][tindex - 1];
                        dp = dp + tmatrix[i][j] * dq;
                    }
                    fdp[i][it] += dp;
                }
            }
        }

       tindex++;
    }

    for (int it = 0; it < tD.size(); ++it)
    {
        qDebug() << fdp[0][it];
    }
}