#include "../include/LinearSystem.h"

#include <cmath>
#include <iostream>

using namespace std;

/**
 * @file LinearSystem.cpp
 * @brief Реализация полной специализации LinearSystem<double, 3>.
 *
 * Содержит конструкторы, геттеры, статический счётчик, метод Крамера
 * и явную специализацию глобальной функции solve для систем 3x3.
 */

/// @brief Статический счётчик для полной специализации 3x3
int LinearSystem<double, 3>::totalSystemsSolved = 0;

/**
 * @brief Конструктор по умолчанию для системы 3x3
 * @details Инициализирует матрицу A и вектор b нулями
 */
LinearSystem<double, 3>::LinearSystem() {
    for (int i = 0; i < 3; i++) {
        b[i] = 0.0;
        for (int j = 0; j < 3; j++) {
            A[i][j] = 0.0;
        }
    }
}

/**
 * @brief Конструктор из готовых матрицы и вектора
 * @param a Матрица 3x3
 * @param rhs Вектор свободных членов
 */
LinearSystem<double, 3>::LinearSystem(const double (&a)[3][3], const double (&rhs)[3]) {
    for (int i = 0; i < 3; i++) {
        b[i] = rhs[i];
        for (int j = 0; j < 3; j++) {
            A[i][j] = a[i][j];
        }
    }
}

/// @brief Получить элемент матрицы A[i][j]
double LinearSystem<double, 3>::getA(size_t i, size_t j) const { return A[i][j]; }

/// @brief Получить свободный член b[i]
double LinearSystem<double, 3>::getB(size_t i) const { return b[i]; }

/// @brief Получить количество успешно решённых систем
int LinearSystem<double, 3>::getTotalSystemsSolved() { return totalSystemsSolved; }

/// @brief Увеличить счётчик успешно решённых систем
void LinearSystem<double, 3>::registerSolved() { totalSystemsSolved++; }

/**
 * @brief Определитель 3x3 через развёрнутую формулу
 * @param m Матрица 3x3
 * @return Определитель
 * @details Использует разложение по первой строке с раскрытием
 *          определителей второго порядка.
 */
double LinearSystem<double, 3>::det3(const double (&m)[3][3]) {
    return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
        - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
        + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}

/**
 * @brief Метод Крамера для системы 3x3
 * @param x Массив для результата
 * @return true при успехе, false если определитель равен 0
 * @details Вычисляет определитель матрицы A, затем для каждого столбца
 *          подставляет вектор b и вычисляет определитель заменённой матрицы.
 * @warning При нулевом определителе сообщение выводится в cerr
 */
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

/**
 * @brief Явная специализация solve для LinearSystem<double, 3>
 * @param sys Система 3x3
 * @param x Массив для результата
 * @return true при успехе, false если система вырождена
 * @details Вызывает solveCramer() и при успехе увеличивает
 *          статический счётчик решённых систем.
 */
template <>
bool solve<double, 3>(const LinearSystem<double, 3>& sys, double (&x)[3]) {
    cout << "[Специализация] Решение системы 3x3 методом Крамера" << endl;

    bool ok = sys.solveCramer(x);
    if (ok) {
        LinearSystem<double, 3>::registerSolved();
    }

    return ok;
}
