#include <iostream>
#include <fstream>
#include <clocale>
#include <string>
#include "include/LinearSystem.h"

using namespace std;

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
    cout << "Решение систем LinearSystem<double, 3>: " << LinearSystem<double, 3>::getTotalSystemsSolved() << endl;

    return 0;
}