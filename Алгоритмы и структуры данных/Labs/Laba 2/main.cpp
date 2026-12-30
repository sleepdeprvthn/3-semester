#include <iostream>
#include <windows.h>
#include <string>
#include <chrono>
#include <vector>
#include "Average.h"
#include "Nullable.h"

using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);

    int a[] = {2, 4, 6, 8};
    double b[] = {1.5, 2.5, 3.5};

    cout << "Среднее int: " << average(a, 4) << endl;
    cout << "Среднее double: " << average(b, 3) << endl;

    try {
        average(a, 0);
    } catch (const invalid_argument& error) {
        cout << error.what() << endl;
    }

    Nullable<int> empty;
    Nullable<int> number(0);
    Nullable<string> word("Привет");

    cout << boolalpha;
    cout << "Пустой объект: " << empty.hasValue() << endl;
    cout << "Число 0: " << number.hasValue() << endl;
    cout << "Значение: " << number.getValue() << endl;
    cout << "Строка: " << word.getValue() << endl;

    number.reset();
    cout << "После reset: " << number.hasValue() << endl;

    try {
        number.getValue();
    } catch (const logic_error& error) {
        cout << error.what() << endl;
    }

    // сравниваем время 100 вызовов на одинаковых массивах
    for (int n : {1000, 10000, 100000}) {
        vector<double> data(n);
        for (int i = 0; i < n; i++) {
            data[i] = i + 1;
        }

        double result = 0;
        auto start = chrono::steady_clock::now();
        for (int i = 0; i < 100; i++) {
            result += average(data.data(), n);
        }
        auto finish = chrono::steady_clock::now();

        cout << "\nn = " << n << endl;
        cout << "Цикл, мкс: "
             << chrono::duration_cast<chrono::microseconds>(finish - start).count()
             << ", среднее: " << result / 100 << endl;

        result = 0;
        start = chrono::steady_clock::now();
        for (int i = 0; i < 100; i++) {
            result += averageSTL(data.data(), n);
        }
        finish = chrono::steady_clock::now();

        cout << "accumulate, мкс: "
             << chrono::duration_cast<chrono::microseconds>(finish - start).count()
             << ", среднее: " << result / 100 << endl;
    }

    return 0;
}
