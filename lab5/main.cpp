/**
 * @file main.cpp
 * @brief Демонстрация работы шаблонного класса LinearSystem.
 *
 * Читает 10 систем 3x3 из data.txt, выводит их, демонстрирует
 * дружественную функцию scaleEquation, полную специализацию
 * LinearSystem<double, 3> (метод Крамера), общий шаблон для 2x2,
 * статические счетчики и ограничение типов.
 */

#include <iostream>
#include <fstream>
#include <clocale>
#include <string>
#include "include/LinearSystem.h"

using namespace std;

/**
 * @brief Точка входа в программу.
 *
 * Последовательно выполняет:
 *  - чтение 10 систем из data.txt;
 *  - вывод систем через printSystem и operator<<;
 *  - демонстрацию scaleEquation;
 *  - решение всех систем (специализация double, 3);
 *  - проверку статического счетчика;
 *  - решение системы 2x2 общим шаблоном;
 *  - проверку вырожденной системы;
 *  - демонстрацию static_assert для неподходящего типа.
 *
 * @return 0 при успехе, 1 при ошибке чтения файла
 */
int main() {
    setlocale(LC_ALL, ".UTF-8");

    cout << "=== Шаблонные функции и классы ===" << endl << endl;

    const int SYSTEM_COUNT = 10;
    LinearSystem<double, 3> systems[SYSTEM_COUNT];

    ifstream file("data.txt");
    if (!file.is_open()) {
        cerr << "Ошибка. Не удалось открыть data.txt" << endl;
        return 1;
    }

    cout << "--- Чтение 10 систем из файла ---" << endl;
    for (int i = 0; i < SYSTEM_COUNT; i++) {
        if (!(file >> systems[i])) {
            cerr << "Ошибка чтения системы №" << i + 1 << endl;
            return 1;
        }
    }
    file.close();

    cout << "Прочитано систем: " << SYSTEM_COUNT << endl << endl;

    cout << "--- Вывод систем (operator<< и printSystem) ---" << endl;
    for (int i = 0; i < SYSTEM_COUNT; i++) {
        printSystem(systems[i], "Система " + to_string(i + 1));
    }
    cout << endl;

    cout << "--- Дружественная функция scaleEquation ---" << endl;
    printSystem(systems[0], "Система 1 до умножения");
    scaleEquation(systems[0], 0, 2.0);
    printSystem(systems[0], "Система 1 после умножения уравнения 1 на 2");

    scaleEquation(systems[0], 5, 2.0);
    scaleEquation(systems[0], 0, 0.0);
    cout << endl;

    cout << "--- Решение систем ---" << endl;
    for (int i = 0; i < SYSTEM_COUNT; i++) {
        double x[3];

        cout << "Система " << i + 1 << ":" << endl;

        if (solve(systems[i], x)) {
            cout << " x1 = " << x[0] << ", x2 = " << x[1] << ", x3 = " << x[2] << endl; 
        }
        else {
            cout << " Решение не найдено" << endl;
        }
    }
    cout << endl;

    cout << "--- Статический счетчик ---" << endl;
    cout << "Решено систем LinearSystem<double, 3>: " << LinearSystem<double, 3>::getTotalSystemsSolved() << endl << endl;

    cout << "--- Общий шаблон: LinearSystem<double, 2> ---" << endl;
    double a2[2][2] = {{2.0, 1.0}, {1.0, 3.0}};
    double b2[2] = {5.0, 10.0};
    LinearSystem<double, 2> sys2(a2, b2);

    printSystem(sys2, "Система 2x2");

    double x2[2];
    if (solve(sys2, x2)) {
        cout << " x1 = " << x2[0] << ", x2 = " << x2[1] << endl;
    }

    cout << "Решено систем LinearSystem<double, 2>: " << LinearSystem<double, 2>::getTotalSystemsSolved()<< endl << endl;

    cout << "--- Вырожденная система 3x3 ---" << endl;
    double aBad[3][3] = {{1.0, 2.0, 3.0}, {2.0, 4.0, 6.0}, {1.0, 1.0, 1.0}};
    double bBad[3] = {1.0, 2.0, 3.0};
    LinearSystem<double, 3> bad(aBad, bBad);

    printSystem(bad, "Вырожденная система");

    double xBad[3];
    if (!solve(bad, xBad)) {
        cout << "Ожидаемо: система не имеет единственного решения" << endl;
    }

    cout << "Счетчик double, 3 после вырожденной системы: " << LinearSystem<double, 3>::getTotalSystemsSolved() << endl << endl;

    cout << "--- Ограничение типов ---" << endl;
    // LinearSystem<int, 3> invalid; // ошибка компиляции: static_assert
    cout << "LinearSystem<int, 3> не компилируется: т.к. есть static_assert is_floating_point" << endl;

    // operator>> работает не только с ifstream, но и с клавиатурой:
    // LinearSystem<double, 3> fromKeyboard;
    // cin >> fromKeyboard;
    // cout << fromKeyboard;

    cout << endl;

    cout << "=== Завершение программы ===" << endl;

    return 0;
}
