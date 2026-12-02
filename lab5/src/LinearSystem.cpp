#include "../include/LinearSystem.h"

#include <cmath>
#include <iostream>

using namespace std;

int LinearSystem<double, 3>::totalSystemsSolved = 0;

LinearSystem<double, 3>::LinearSystem() {
    for (int i = 0; i < 3; i++) {
        b[i] = 0.0;
        for (int j = 0; j < 3; j++) {
            A[i][j] = 0.0;
        }
    }
}

LinearSystem<double, 3>::LinearSystem(const double (&a)[3][3], const double (&rhs)[3]) {
    for (int i = 0; i < 3; i++) {
        b[i] = rhs[i];
        for (int j = 0; j < 3; j++) {
            A[i][j] = a[i][j];
        }
    }
}

double LinearSystem<double, 3>::getA(size_t i, size_t j) const { return A[i][j]; }
double LinearSystem<double, 3>::getB(size_t i) const { return b[i]; }

int LinearSystem<double, 3>::getTotalSystemsSolved() { return totalSystemsSolved; }
void LinearSystem<double, 3>::registerSolved() { totalSystemsSolved++; }

double LinearSystem<double, 3>::det3(const double (&m)[3][3]) {
    return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
        - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
        + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}

bool LinearSystem<double, 3>::solveCramer(double (&x)[3]) const {
    double detA = det3(A);
    if (std::abs(detA) < 1e-9) {
        cerr << "Ошибка. Определитель матрицы равен 0" << endl;
        return false;
    }

    for (int col = 0; col < 3; col++) {
        double temp[3][3];

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                temp[i][j] = A[i][j];
            }
            temp[i][col] = b[i];
        }

        x[col] = det3(temp) / detA;
    }

    return true;
}

template <>
bool solve<double, 3>(const LinearSystem<double, 3>& sys, double (&x)[3]) {
    cout << "[Специализация] Решение системы 3x3 методом Крамера" << endl;

    bool ok = sys.solveCramer(x);
    if (ok) {
        LinearSystem<double, 3>::registerSolved();
    }

    return ok;
}