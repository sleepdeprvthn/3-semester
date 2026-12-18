#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "Average.h"
#include "Nullable.h"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

void showAverage() {
    int a[] = {2, 4, 6, 8};
    double b[] = {1.5, 2.5, 3.5};

    cout << "1. Среднее арифметическое\n";
    cout << "int {2, 4, 6, 8} = " << average(a, 4) << '\n';
    cout << "double {1.5, 2.5, 3.5} = " << average(b, 3) << '\n';

    try {
        average(a, 0);
    } catch (const invalid_argument& error) {
        cout << "При n = 0: " << error.what() << '\n';
    }
}

void showNullable() {
    cout << "\n2. Проверка Nullable<T>\n" << boolalpha;
    Nullable<int> empty;
    Nullable<int> number(0);
    Nullable<string> word("Привет");

    cout << "Пустой объект, hasValue = " << empty.hasValue() << '\n';
    cout << "Число " << number.getValue() << ", hasValue = "
         << number.hasValue() << '\n';
    cout << "Строка: " << word.getValue() << '\n';

    number.reset();
    cout << "После reset, hasValue = " << number.hasValue() << '\n';
    try {
        number.getValue();
    } catch (const logic_error& error) {
        cout << "Чтение после reset: " << error.what() << '\n';
    }
}

// Измеряем общее время 100 вызовов на одном массиве.
double measure(double arr[], int n, bool useSTL) {
    volatile double result = 0; // Сохраняем результат каждого вызова.
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < 100; ++i) {
        if (useSTL) {
            result = averageSTL(arr, n);
        } else {
            result = average(arr, n);
        }
    }
    auto finish = chrono::steady_clock::now();
    (void)result;
    return chrono::duration<double, milli>(finish - start).count();
}

void compareTime() {
    cout << "\n3. Время 100 вызовов, мс\n";
    cout << "       n       Цикл   accumulate\n";
    cout << fixed << setprecision(3);
    for (int n : {1000, 10000, 100000}) {
        // Заполнение массива и проверка ответов идут до замера.
        vector<double> data(n);
        for (int i = 0; i < n; ++i) {
            data[i] = i + 1;
        }
        if (average(data.data(), n) != averageSTL(data.data(), n)) {
            throw logic_error("Результаты не совпали");
        }
        double loop = measure(data.data(), n, false);
        double stl = measure(data.data(), n, true);
        cout << setw(8) << n << setw(11) << loop << setw(13) << stl << '\n';
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    showAverage();
    showNullable();
    compareTime();
    return 0;
}
