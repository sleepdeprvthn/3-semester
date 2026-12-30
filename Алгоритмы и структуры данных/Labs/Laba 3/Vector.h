#pragma once
#include <iostream>
#include <stdexcept>

template <typename T>
class Vector {
private:
    T* data = nullptr;
    int size = 0;
    int capacity = 0;

public:
    Vector() {}

    Vector(int n, const T& value) {
        if (n < 0) {
            throw std::invalid_argument("Отрицательный размер");
        }
        data = new T[n];
        size = n;
        capacity = n;

        for (int i = 0; i < size; i++) {
            data[i] = value;
        }
    }

    ~Vector() {
        delete[] data;
    }

    // выделяем отдельную память для копии
    Vector(const Vector& other) {
        size = other.size;
        capacity = other.capacity;
        data = new T[capacity];

        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            T* newData = new T[other.capacity];
            for (int i = 0; i < other.size; i++) {
                newData[i] = other.data[i];
            }

            delete[] data;
            data = newData;
            size = other.size;
            capacity = other.capacity;
        }
        return *this;
    }

    // забираем массив у другого вектора
    Vector(Vector&& other) noexcept {
        data = other.data;
        size = other.size;
        capacity = other.capacity;

        other.data = nullptr;
        other.size = 0;
        other.capacity = 0;
    }

    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            delete[] data;

            data = other.data;
            size = other.size;
            capacity = other.capacity;

            other.data = nullptr;
            other.size = 0;
            other.capacity = 0;
        }
        return *this;
    }

    void push_back(const T& value) {
        if (size == capacity) {
            int newCapacity = 1;
            if (capacity > 0) {
                newCapacity = capacity * 2;
            }

            T* newData = new T[newCapacity];
            for (int i = 0; i < size; i++) {
                newData[i] = data[i];
            }
            newData[size] = value;

            delete[] data;
            data = newData;
            capacity = newCapacity;
        } else {
            data[size] = value;
        }
        size++;
    }

    void pop_back() {
        if (size == 0) {
            throw std::out_of_range("Вектор пуст");
        }
        size--;
    }

    int find(const T& value) const {
        for (int i = 0; i < size; i++) {
            if (data[i] == value) {
                return i;
            }
        }
        return -1;
    }

    // сохраняем только элементы, не равные value
    void removeAll(const T& value) {
        int j = 0;
        for (int i = 0; i < size; i++) {
            if (data[i] != value) {
                data[j] = data[i];
                j++;
            }
        }
        size = j;
    }

    void print() const {
        for (int i = 0; i < size; i++) {
            std::cout << data[i] << " ";
        }
        std::cout << "| size = " << size
                  << ", capacity = " << capacity << std::endl;
    }
};
