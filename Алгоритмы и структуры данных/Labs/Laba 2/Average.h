#pragma once
#include <numeric>
#include <stdexcept>

// За один проход складываем n чисел. Время O(n), память O(1).
template <typename T>
T average(T arr[], int n) {
    if (arr == nullptr || n <= 0) {
        throw std::invalid_argument("Массив пуст");
    }

    long double sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += arr[i];
    }
    // При T = int дробная часть отбрасывается.
    return static_cast<T>(sum / n);
}

// Второй способ для сравнения. 0.0L задаёт тип суммы long double.
template <typename T>
T averageSTL(T arr[], int n) {
    if (arr == nullptr || n <= 0) {
        throw std::invalid_argument("Массив пуст");
    }

    long double sum = std::accumulate(arr, arr + n, 0.0L);
    return static_cast<T>(sum / n);
}
