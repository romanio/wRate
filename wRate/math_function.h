#pragma once
#include <vector>
#include <cmath>
#include <functional>
#include <QVector>

constexpr double PI = 3.14159265358979323846;
using Matrix = QVector<QVector<double>>;

void printMatrix(const Matrix& matrix);
bool gaussianElimination(Matrix& matrix, QVector<double>& solution);

// Romberg Integration function

double IntegrationRomberg(std::function<double(double)> func, double lower_limit, double upper_limit, int n_max, double epsilon);