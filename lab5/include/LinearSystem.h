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
void scaleEquation(LinearSyste<T, N>& sys, syze_t eqIndex, T factor);

template <typename T, size_t N>
class LinearSystem {
    statis_assert(is_floating_point_v<T>,
        "Для LinearSystem разрешены только типы с плавающей запятой");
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