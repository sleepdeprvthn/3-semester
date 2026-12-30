#pragma once
#include <stdexcept>

template <typename T>
class Nullable {
private:
    T value{};
    bool filled = false;

public:
    Nullable() {}

    Nullable(const T& initial) {
        value = initial;
        filled = true;
    }

    bool hasValue() const {
        return filled;
    }

    const T& getValue() const {
        if (!filled) {
            throw std::logic_error("Значение отсутствует");
        }
        return value;
    }

    void reset() {
        filled = false;
    }
};
