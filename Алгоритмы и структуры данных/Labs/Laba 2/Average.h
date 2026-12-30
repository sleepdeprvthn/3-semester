#pragma once
#include <numeric>
#include <stdexcept>

template <typename T>
T average(T arr[], int n) {
    if (arr == nullptr || n <= 0) {
        throw std::invalid_argument("Массив пуст");
    }

    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

// второй способ для сравнения времени
template <typename T>
T averageSTL(T arr[], int n) {
    if (arr == nullptr || n <= 0) {
        throw std::invalid_argument("Массив пуст");
    }

    double sum = std::accumulate(arr, arr + n, 0.0);
    return sum / n;
}
