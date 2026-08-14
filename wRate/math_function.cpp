#include "math_function.h"
#include <QDebug>
using Matrix = QVector<QVector<double>>;

// Function to print the current state of the augmented matrix
void printMatrix(const Matrix& matrix) {
    int rows = matrix.size();
    int cols = matrix[0].size();

    for (int i = 0; i < rows; ++i) {
        QString rowStr = "";
        for (int j = 0; j < cols; ++j) {
            // Format output to look like an augmented matrix [A | B]
            if (j == cols - 1) rowStr += "| ";
            rowStr += QString::number(matrix[i][j], 'f', 4).rightJustified(10, ' ') + " ";
        }
        qDebug().noquote() << rowStr;
    }
    qDebug().noquote() << "--------------------------------------------------";
}

// Function to perform Gaussian Elimination with Partial Pivoting

bool gaussianElimination(Matrix& matrix, QVector<double>& solution) {
    int n = matrix.size(); // Number of equations

    for (int i = 0; i < n; ++i) {
        // 1. Partial Pivoting: Find the row with the largest absolute value in the current column
        int maxRow = i;
        for (int k = i + 1; k < n; ++k) {
            if (std::abs(matrix[k][i]) > std::abs(matrix[maxRow][i])) {
                maxRow = k;
            }
        }

        // Swap the current row with the pivot row if necessary
        if (maxRow != i) {
            std::swap(matrix[i], matrix[maxRow]);
        }

        // Check for singularity (division by zero)
        if (std::abs(matrix[i][i]) < 1e-12) {
            qCritical() << "Error: Matrix is singular or has no unique solution.";
            return false;
        }

        // 2. Forward Elimination: Eliminate entries below the pivot element
        for (int k = i + 1; k < n; ++k) {
            double factor = matrix[k][i] / matrix[i][i];
            for (int j = i; j <= n; ++j) { // Includes the augmented column (n)
                matrix[k][j] -= factor * matrix[i][j];
            }
        }
    }

    // 3. Back Substitution: Solve for variables starting from the bottom row
    solution.resize(n);
    for (int i = n - 1; i >= 0; --i) {
        double sum = 0.0;
        for (int j = i + 1; j < n; ++j) {
            sum += matrix[i][j] * solution[j];
        }
        solution[i] = (matrix[i][n] - sum) / matrix[i][i];
    }

    return true;
}

double IntegrationRomberg(std::function<double(double)> func, double lower_limit, double upper_limit, int n_max, double epsilon) {
    std::vector<std::vector<double>> R(n_max, std::vector<double>(n_max));

    if (lower_limit == 0) lower_limit = 1e-9;

    double h = upper_limit - lower_limit;

    // First step: Trapezoidal rule with 1 segment
    R[0][0] = 0.5 * h * (func(lower_limit) + func(upper_limit));

    for (int i = 1; i < n_max; ++i)
    {
        h /= 2.0;

        double sum = 0.0;

        // Refined Trapezoidal rule
        for (int k = 1; k <= std::pow(2, i) - 1; k += 2)
        {
            sum += func(lower_limit + k * h);
        }

        R[i][0] = 0.5 * R[i - 1][0] + sum * h;

        // Richardson Extrapolation to fill the row
        for (int j = 1; j <= i; ++j) {
            R[i][j] = R[i][j - 1] + (R[i][j - 1] - R[i - 1][j - 1]) / (std::pow(4, j) - 1);
        }

        // Check for convergence
        if (i > 1 && std::abs(R[i][i] - R[i - 1][i - 1]) < epsilon) {
            return R[i][i];
        }
    }
    return R[n_max - 1][n_max - 1];
};