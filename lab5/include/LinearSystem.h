#ifndef LINEARSYSTEM_H
#define LINEARSYSTEM_H

#include <cstddef>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <type_traits>

using namespace std;

template <typename T, size_t N>
class LinearSystem;

template <typename T, size_t N>
bool solve(const LinearSystem<T, N>& sys, T (&x)[N]);

template <typename T, size_t N>
void scaleEquation(LinearSystem<T, N>& sys, size_t eqIndex, T factor) {
    if (eqIndex >= N) {
        cerr << "Ошибка. Индекс уравнения " << eqIndex << " вне диапазона [0, " << N - 1 << "]" << endl;
        return;
    }
    if (factor == T(0)) {
        cerr << "Ошибка. Коэффициент не может быть равен 0" << endl;
        return;
    }

    for (size_t j = 0; j < N; j++) {
        sys.A[eqIndex][j] *= factor;
    }
    sys.b[eqIndex] *= factor;

    cout << "Уравнение " << eqIndex + 1 << " умножено на " << factor << endl;
}

template <typename T, size_t N>
class LinearSystem {
    static_assert(is_floating_point_v<T>, "Для LinearSystem разрешены только типы с плавающей запятой");
    static_assert(N > 0, "N должно быть положительным");

private:
    T A[N][N]; // матрица коэффициентов
    T b[N]; // вектор свободных членов
    static int totalSystemsSolved; // счетчик решенных систем

public:
    LinearSystem();
    LinearSystem(const T (&a)[N][N], const T (&rhs)[N]);

    T getA(size_t i, size_t j) const;
    T getB(size_t i) const;

    static int getTotalSystemsSolved();
    static void registerSolved();

    friend void scaleEquation<T, N>(LinearSystem<T, N>&, size_t, T);
};

template <typename T, size_t N>
int LinearSystem<T, N>::totalSystemsSolved = 0;

template <typename T, size_t N>
LinearSystem<T, N>::LinearSystem() {
    for (size_t i = 0; i < N; i++) {
        b[i] = T(0);
        for (size_t j = 0; j < N; j++) {
            A[i][j] = T(0);
        }
    }
}

template <typename T, size_t N>
LinearSystem<T, N>::LinearSystem(const T (&a)[N][N], const T (&rhs)[N]) {
    for (size_t i = 0; i < N; i++) {
        b[i] = rhs[i];
        for (size_t j = 0; j < N; j++) {
            A[i][j] = a[i][j];
        }
    }
}

template <typename T, size_t N>
T LinearSystem<T, N>::getA(size_t i, size_t j) const {
    return A[i][j];
}

template <typename T, size_t N>
T LinearSystem<T, N>::getB(size_t i) const {
    return b[i];
}

template <typename T, size_t N>
int LinearSystem<T, N>::getTotalSystemsSolved() {
    return totalSystemsSolved;
}

template <typename T, size_t N>
void LinearSystem<T, N>::registerSolved() {
    totalSystemsSolved++;
}

template <>
class LinearSystem<double, 3> {
private:
    double A[3][3];
    double b[3];
    static int totalSystemsSolved;

    static double det3(const double (&m)[3][3]);

public:
    LinearSystem();
    LinearSystem(const double (&a)[3][3], const double (&rhs)[3]);

    double getA(size_t i, size_t j) const;
    double getB(size_t i) const;

    bool solveCramer(double (&x)[3]) const;

    static int getTotalSystemsSolved();
    static void registerSolved();

    friend void scaleEquation<double, 3>(LinearSystem<double, 3>&, size_t, double);
};

template <>
bool solve<double, 3>(const LinearSystem<double, 3>& sys, double (&x)[3]);

template <typename T, size_t N>
bool solve(const LinearSystem<T, N>& sys, T (&x)[N]) {
    T m[N][N];
    T rhs[N];

    for (size_t i = 0; i < N; i++) {
        rhs[i] = sys.getB(i);
        for (size_t j = 0; j < N; j++) {
            m[i][j] = sys.getA(i, j);
        }
    }

    cout << "[Шаблон] Решение системы " << N << "x" << N << " методом Гаусса" << endl;

    const T eps = T(1e-9);
    for (size_t k = 0; k < N; k++) {
        size_t pivot = k;
        for (size_t i = k + 1; i < N; i++) {
            if (abs(m[i][k]) > abs(m[pivot][k])) {
                pivot = i;
            }
        }

        if (abs(m[pivot][k]) < eps) {
            cerr << "Ошибка. Система вырождена или близка к вырожденной" << endl;
            return false;
        }

        if (pivot != k) {
            for (size_t j = 0; j = N; j++) {
                T temp = m[k][j];
                m[k][j] = m[pivot][j];
                m[pivot][j] = temp;
            }
            T temp = rhs[k];
            rhs[k] = rhs[pivot];
            rhs[pivot] = temp;
        }

        for (size_t i = k + 1; i < N; i++) {
            T factor = m[i][k] / m[k][k];
            for (size_t j = k; j < N; j++) {
                m[i][j] -= factor * m[k][j];
            }
            rhs[i] -= factor * rhs[k];
        }
    }

    for (int i = int(N) - 1; i >= 0; i--) {
        T sum = rhs[i];
        for (size_t j = size_t(i) + 1; j < N; j++) {
            sum -= m[i][j] * x[j];
        }
        x[i] = sum / m[i][i];
    }

    LinearSystem<T, N>::registerSolved();
    return true;
}


template <typename T, size_t N>
ostream& operator<<(ostream& os, const LinearSystem<T, N>& sys) {
    for (size_t i = 0; i < N; i++) {
        os << "[";
        for (size_t j = 0; j < N; j++) {
            os << setw(8) << sys.getA(i, j);
        }
        os << " |" << setw(8) << sys.getB(i) << " ]" << endl;
    }
    return os;
}

template <typename T, size_t N>
istream& operator>>(istream& is, LinearSystem<T, N>& sys) {
    T a[N][N];
    T rhs[N];

    for (size_t i = 0; i < N; i++) {
        for (size_t j = 0; j < N; j++) {
            if (!(is >> a[i][j])) {
                return is;
            }
        }
    }
    for (size_t i = 0; i < N; i++) {
        if (!(is >> rhs[i])) {
            return is;
        }
    }

    sys = LinearSystem<T, N>(a, rhs);
    return is;
}

template <typename T, size_t N>
void printSystem(const LinearSystem<T, N>& sys, const string& title = "СЛАУ") {
    cout << "--- " << title << " (" << N << "x" << N << ") ---" << endl;
    cout << sys;
}

#endif