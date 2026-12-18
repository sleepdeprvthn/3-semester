#pragma once
#include <stdexcept>

template <typename T>
class Nullable {
private:
    T value{};           // Место для значения
    bool filled = false; // Ноль тоже может быть заданным значением

public:
    Nullable() = default;

    // Создаём объект с копией переданного значения.
    Nullable(const T& initial) : value(initial), filled(true) {}

    bool hasValue() const {
        return filled;
    }

    // Возвращаем ссылку без копирования.
    const T& getValue() const {
        if (!filled) {
            throw std::logic_error("Значение отсутствует");
        }
        return value;
    }

    // После сброса доступ к значению закрыт.
    void reset() {
        filled = false;
    }
};
