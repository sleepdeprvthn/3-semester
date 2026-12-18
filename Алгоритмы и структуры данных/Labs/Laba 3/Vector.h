#pragma once
#include <iostream>
#include <stdexcept>
#include <utility>
#include <limits>

// Динамический массив для типов с конструктором по умолчанию.
template <typename T>
class Vector {
    T* data = nullptr;
    int size = 0;
    int capacity = 0;

    // Обмениваемся массивами без копирования элементов.
    void swap(Vector& other) noexcept {
        std::swap(data, other.data);
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
    }

public:
    Vector() = default;

    Vector(int n, const T& value) : Vector() {
        if (n < 0) throw std::invalid_argument("Отрицательный размер");
        if (n == 0) return;
        data = new T[n];
        capacity = n;
        for (int i = 0; i < n; ++i) data[i] = value;
        size = n;
    }

    // 1. Деструктор освобождает массив.
    ~Vector() {
        delete[] data;
    }

    // 2. Копия получает отдельный участок памяти.
    Vector(const Vector& other) : Vector() {
        if (other.size == 0) return;
        data = new T[other.size];
        capacity = other.size;
        for (int i = 0; i < other.size; ++i) data[i] = other.data[i];
        size = other.size;
    }

    // 3. После обмена временная копия освободит старый массив.
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            Vector copy(other);
            swap(copy);
        }
        return *this;
    }

    // 4. Новый вектор забирает массив, источник становится пустым.
    Vector(Vector&& other) noexcept {
        swap(other);
    }

    // 5. Перемещающее присваивание.
    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            Vector temp(std::move(other));
            swap(temp);
        }
        return *this;
    }

    void push_back(const T& value) {
        if (size == capacity) {
            if (capacity > std::numeric_limits<int>::max() / 2)
                throw std::length_error("Слишком большой массив");
            int next = (capacity == 0) ? 1 : capacity * 2;
            Vector bigger;
            bigger.data = new T[next];
            bigger.capacity = next;
            for (int i = 0; i < size; ++i) bigger.data[i] = data[i];
            bigger.size = size;
            bigger.data[size] = value;
            swap(bigger);
        } else {
            data[size] = value;
        }
        ++size;
    }

    void pop_back() {
        if (size == 0) throw std::out_of_range("Вектор пуст");
        --size;
    }

    T& operator[](int index) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Индекс за границами вектора");
        return data[index];
    }

    int find(const T& value) const {
        for (int i = 0; i < size; ++i)
            if (data[i] == value) return i;
        return -1;
    }

    // Сдвигаем оставшиеся элементы в начало за один проход.
    void removeAll(T value) {
        int write = 0;
        for (int i = 0; i < size; ++i) {
            if (!(data[i] == value)) {
                if (write != i) data[write] = data[i];
                ++write;
            }
        }
        size = write;
    }

    void print() const {
        std::cout << "[ ";
        for (int i = 0; i < size; ++i) std::cout << data[i] << " ";
        std::cout << "] size=" << size << ", capacity=" << capacity << '\n';
    }
};
