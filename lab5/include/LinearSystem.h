#ifndef LINEARSYSTEM_H
#define LINEARSYSTEM_H

#include <cstddef>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <type_traits>

using namespace std;

/**
 * @file LinearSystem.h
 * @brief Заголовочный файл шаблонного класса LinearSystem.
 *
 * Содержит основной шаблон класса, его полную специализацию для double, 3,
 * а также объявления глобальных шаблонных функций solve, scaleEquation,
 * printSystem и перегрузок операторов ввода-вывода.
 */

/// @brief Предварительное объявление шаблонного класса
template <typename T, size_t N>
class LinearSystem;

/**
 * @brief Решить СЛАУ методом Гаусса
 * @tparam T Тип элементов (floating point)
 * @tparam N Размерность системы
 * @param sys Система
 * @param x Массив для результата
 * @return true при успехе, false если система вырождена
 */
template <typename T, size_t N>
bool solve(const LinearSystem<T, N>& sys, T (&x)[N]);

/**
 * @brief Умножить уравнение системы на коэффициент
 * @tparam T Тип элементов
 * @tparam N Размерность системы
 * @param sys Система
 * @param eqIndex Индекс уравнения
 * @param factor Множитель
 */
template <typename T, size_t N>
void scaleEquation(LinearSystem<T, N>& sys, size_t eqIndex, T factor);

/**
 * @class LinearSystem
 * @brief Шаблонный класс СЛАУ фиксированной размерности.
 *
 * Хранит матрицу коэффициентов A[N][N] и вектор свободных членов b[N].
 * N — нетиповой шаблонный параметр, известный на этапе компиляции.
 * Для решения используется метод Гаусса.
 *
 * @tparam T Тип элементов. Разрешены только типы с плавающей точкой.
 * @tparam N Количество уравнений и неизвестных (N > 0).
 *
 * @warning При попытке подставить целочисленный тип срабатывает
 *          static_assert и программа не компилируется.
 */
template <typename T, size_t N>
class LinearSystem {
    static_assert(is_floating_point_v<T>, "Для LinearSystem разрешены только типы с плавающей запятой");
    static_assert(N > 0, "N должно быть положительным");

private:
    T A[N][N];                      ///< Матрица коэффициентов
    T b[N];                         ///< Вектор свободных членов
    static int totalSystemsSolved;  ///< Счётчик успешно решённых систем

public:
    /**
     * @brief Конструктор по умолчанию
     * @details Заполняет матрицу A и вектор b нулями
     */
    LinearSystem();

    /**
     * @brief Конструктор из готовых матрицы и вектора
     * @param a Матрица коэффициентов
     * @param rhs Вектор свободных членов
     */
    LinearSystem(const T (&a)[N][N], const T (&rhs)[N]);

    /// @brief Получить элемент матрицы A[i][j]
    T getA(size_t i, size_t j) const;

    /// @brief Получить свободный член b[i]
    T getB(size_t i) const;

    /// @brief Получить количество успешно решённых систем
    static int getTotalSystemsSolved();

    /// @brief Увеличить счётчик успешно решённых систем
    static void registerSolved();

    /// @brief Дружественная шаблонная функция умножения уравнения на коэффициент
    friend void scaleEquation<T, N>(LinearSystem<T, N>&, size_t, T);
};

/// @brief Определение статического счётчика для каждой инстанциации шаблона
template <typename T, size_t N>
int LinearSystem<T, N>::totalSystemsSolved = 0;

/**
 * @brief Конструктор по умолчанию
 * @details Инициализирует матрицу A и вектор b нулями
 */
template <typename T, size_t N>
LinearSystem<T, N>::LinearSystem() {
    for (size_t i = 0; i < N; i++) {
        b[i] = T(0);
        for (size_t j = 0; j < N; j++) {
            A[i][j] = T(0);
        }
    }
}

/**
 * @brief Конструктор из готовых матрицы и вектора
 * @param a Матрица коэффициентов
 * @param rhs Вектор свободных членов
 */
template <typename T, size_t N>
LinearSystem<T, N>::LinearSystem(const T (&a)[N][N], const T (&rhs)[N]) {
    for (size_t i = 0; i < N; i++) {
        b[i] = rhs[i];
        for (size_t j = 0; j < N; j++) {
            A[i][j] = a[i][j];
        }
    }
}

/// @brief Получить элемент матрицы A[i][j]
template <typename T, size_t N>
T LinearSystem<T, N>::getA(size_t i, size_t j) const { return A[i][j]; }

/// @brief Получить свободный член b[i]
template <typename T, size_t N>
T LinearSystem<T, N>::getB(size_t i) const { return b[i]; }

/// @brief Получить количество успешно решённых систем
template <typename T, size_t N>
int LinearSystem<T, N>::getTotalSystemsSolved() { return totalSystemsSolved; }

/// @brief Увеличить счётчик успешно решённых систем
template <typename T, size_t N>
void LinearSystem<T, N>::registerSolved() { totalSystemsSolved++; }

/**
 * @class LinearSystem<double, 3>
 * @brief Полная специализация для решения систем 3x3 методом Крамера.
 *
 * Отдельная реализация хранит матрицу 3x3 и вектор из трёх элементов.
 * Вместо метода Гаусса используется метод Крамера с развёрнутой
 * формулой определителя, что уменьшает объём вычислений для N = 3.
 *
 * @note Специализация имеет собственный статический счётчик
 *       totalSystemsSolved, независимый от основного шаблона.
 */
template <>
class LinearSystem<double, 3> {
private:
    double A[3][3];                 ///< Матрица коэффициентов
    double b[3];                    ///< Вектор свободных членов
    static int totalSystemsSolved;  ///< Счётчик успешно решённых систем 3x3

    /**
     * @brief Определитель матрицы 3x3
     * @param m Матрица 3x3
     * @return Определитель
     * @details Используется развёрнутая формула через элементы матрицы
     */
    static double det3(const double (&m)[3][3]);

public:
    /**
     * @brief Конструктор по умолчанию
     * @details Заполняет матрицу A и вектор b нулями
     */
    LinearSystem();

    /**
     * @brief Конструктор из готовых матрицы и вектора
     * @param a Матрица 3x3
     * @param rhs Вектор свободных членов
     */
    LinearSystem(const double (&a)[3][3], const double (&rhs)[3]);

    /// @brief Получить элемент матрицы A[i][j]
    double getA(size_t i, size_t j) const;

    /// @brief Получить свободный член b[i]
    double getB(size_t i) const;

    /**
     * @brief Решить систему 3x3 методом Крамера
     * @param x Массив для результата
     * @return true при успехе, false если определитель равен 0
     * @warning При нулевом определителе сообщение выводится в cerr
     */
    bool solveCramer(double (&x)[3]) const;

    /// @brief Получить количество успешно решённых систем
    static int getTotalSystemsSolved();

    /// @brief Увеличить счётчик успешно решённых систем
    static void registerSolved();

    /// @brief Дружественная шаблонная функция умножения уравнения на коэффициент
    friend void scaleEquation<double, 3>(LinearSystem<double, 3>&, size_t, double);
};

/**
 * @brief Явная специализация solve для LinearSystem<double, 3>
 * @param sys Система 3x3
 * @param x Массив для результата
 * @return true при успехе, false если система вырождена
 * @note Вызывает метод Крамера и увеличивает статический счётчик
 */
template <>
bool solve<double, 3>(const LinearSystem<double, 3>& sys, double (&x)[3]);

/**
 * @brief Умножить уравнение на коэффициент (friend-функция)
 * @tparam T Тип элементов
 * @tparam N Размерность системы
 * @param sys Система
 * @param eqIndex Индекс уравнения
 * @param factor Множитель
 * @warning Если индекс вне диапазона [0, N-1] или factor == 0,
 *          выводится сообщение об ошибке, система не меняется
 * @note Дружественная функция, имеет доступ к приватным A и b
 */
template <typename T, size_t N>
void scaleEquation(LinearSystem<T, N>& sys, size_t eqIndex, T factor) {
    if (eqIndex >= N) {
        cerr << "Ошибка. Индекс уравнения " << eqIndex
             << " вне диапазона [0, " << N - 1 << "]" << endl;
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

/**
 * @brief Решить СЛАУ методом Гаусса с выбором главного элемента
 * @tparam T Тип элементов
 * @tparam N Размерность системы
 * @param sys Система
 * @param x Массив для результата
 * @return true при успехе, false если система вырождена
 * @details Копирует матрицу и вектор, выполняет прямой ход с выбором
 *          максимального по модулю элемента в столбце, затем обратный ход.
 * @warning При близком к нулю ведущем элементе решение не выполняется
 */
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

    cout << "[Шаблон] Решение системы " << N << "x" << N
         << " методом Гаусса" << endl;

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
            for (size_t j = 0; j < N; j++) {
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

/**
 * @brief Вывести СЛАУ в поток в виде расширенной матрицы [A | b]
 * @tparam T Тип элементов
 * @tparam N Размерность системы
 * @param os Поток вывода
 * @param sys Система
 * @return Ссылка на поток
 * @note Позволяет писать: cout << system;
 */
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

/**
 * @brief Считать СЛАУ из потока
 * @tparam T Тип элементов
 * @tparam N Размерность системы
 * @param is Поток ввода
 * @param sys Система
 * @return Ссылка на поток
 * @details Сначала читаются N*N коэффициентов матрицы A, затем N
 *          свободных членов b. При ошибке чтения объект sys не меняется.
 * @note Позволяет писать: cin >> system; file >> system;
 */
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

/**
 * @brief Вывести систему с заголовком
 * @tparam T Тип элементов
 * @tparam N Размерность системы
 * @param sys Система
 * @param title Заголовок над системой
 * @note Использует перегруженный operator<<
 */
template <typename T, size_t N>
void printSystem(const LinearSystem<T, N>& sys, const string& title = "СЛАУ") {
    cout << "--- " << title << " (" << N << "x" << N << ") ---" << endl;
    cout << sys;
}

#endif