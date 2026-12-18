# Лабораторная работа № 1. Композиция и агрегация классов. Статические члены

**Вариант 6, средний уровень**

## Задание

Реализовать композицию на примере книги и её глав, агрегацию на примере автопарка и автомобилей. Добавить статический счётчик объектов `Vehicle` и показать, что после уничтожения автопарка автомобили продолжают существовать.

## Composition.h

```cpp
#pragma once
#include <string>
#include <vector>

class Chapter {
private:
    std::string title;
    int pages;

public:
    Chapter(const std::string& title, int pages);
    ~Chapter();
    void print() const;
};

class Book {
private:
    std::string title;
    std::vector<Chapter> chapters; // Книга владеет главами (композиция)

public:
    Book(const std::string& title);
    ~Book();
    void addChapter(const std::string& title, int pages);
    void print() const;
};
```

## Composition.cpp

```cpp
#include "Composition.h"
#include <iostream>
using namespace std;

Chapter::Chapter(const string& title, int pages) {
    this->title = title;
    this->pages = pages;
    cout << "Создана глава: " << title << '\n';
}

Chapter::~Chapter() {
    cout << "Уничтожена глава: " << title << '\n';
}

void Chapter::print() const {
    cout << title << ", страниц: " << pages << '\n';
}

Book::Book(const string& title) {
    this->title = title;
    // Резервируем место для двух глав демонстрационного примера.
    chapters.reserve(2);
    cout << "Создана книга: " << title << '\n';
}

Book::~Book() {
    cout << "Уничтожается книга: " << title << '\n';
    // vector сам уничтожит все главы после тела деструктора.
}

void Book::addChapter(const string& title, int pages) {
    // Создаём главу непосредственно внутри вектора.
    chapters.emplace_back(title, pages);
}

void Book::print() const {
    cout << "Книга: " << title << '\n';
    for (const Chapter& chapter : chapters) {
        chapter.print();
    }
}
```

## Aggregation.h

```cpp
#pragma once
#include <string>
#include <vector>

class Vehicle {
private:
    std::string model;
    int year;
    std::string number;
    static int count; // Общий счётчик существующих объектов Vehicle

public:
    Vehicle(const std::string& model, int year, const std::string& number);
    Vehicle(const Vehicle& other);
    ~Vehicle();
    static int getCount();
    void print() const;
};

class Fleet {
private:
    std::string name;
    std::vector<Vehicle*> vehicles;

public:
    Fleet(const std::string& name);
    ~Fleet();
    void addVehicle(Vehicle* vehicle);
    void print() const;
};
```

## Aggregation.cpp

```cpp
#include "Aggregation.h"
#include <iostream>
using namespace std;

int Vehicle::count = 0;

Vehicle::Vehicle(const string& model, int year, const string& number) {
    this->model = model;
    this->year = year;
    this->number = number;
    ++count;
    cout << "Создан транспорт: " << model << '\n';
}

// Копия тоже является отдельным объектом и учитывается счётчиком.
Vehicle::Vehicle(const Vehicle& other) {
    model = other.model;
    year = other.year;
    number = other.number;
    ++count;
    cout << "Создана копия транспорта: " << model << '\n';
}

Vehicle::~Vehicle() {
    --count;
    cout << "Уничтожен транспорт: " << model << '\n';
}

int Vehicle::getCount() {
    return count;
}

void Vehicle::print() const {
    cout << model << ", год: " << year << ", номер: " << number << '\n';
}

Fleet::Fleet(const string& name) {
    this->name = name;
    cout << "Создан автопарк: " << name << '\n';
}

Fleet::~Fleet() {
    cout << "Уничтожен автопарк: " << name << '\n';
    // delete не нужен: транспорт создан вне автопарка.
}

void Fleet::addVehicle(Vehicle* vehicle) {
    if (vehicle == nullptr) {
        cout << "Нельзя добавить пустой указатель.\n";
        return;
    }
    vehicles.push_back(vehicle);
}

void Fleet::print() const {
    cout << "Автопарк: " << name << '\n';
    for (Vehicle* vehicle : vehicles) {
        vehicle->print();
    }
}
```

## main.cpp

```cpp
#include <iostream>
#include "Composition.h"
#include "Aggregation.h"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    cout << "=== 1. Композиция: Book и Chapter ===\n";
    {
        Book book("Программирование на C++");
        book.addChapter("Классы и объекты", 20);
        book.addChapter("Отношения между классами", 15);
        book.print();
    } // Книга и её главы уничтожаются вместе.
    cout << "Книга и главы уничтожены.\n\n";

    cout << "=== 2. Агрегация: Fleet и Vehicle ===\n";
    cout << "Объектов Vehicle: " << Vehicle::getCount() << '\n';
    {
        Vehicle v1("Toyota Camry", 2020, "A123BC");
        Vehicle v2("Hyundai Solaris", 2022, "B456CD");
        cout << "После создания транспорта: " << Vehicle::getCount() << '\n';
        {
            Fleet fleet("Городской автопарк");
            fleet.addVehicle(&v1);
            fleet.addVehicle(&v2);
            fleet.addVehicle(nullptr); // Проверка пустого указателя.
            fleet.print();
            cout << "Транспортных средств: " << Vehicle::getCount() << '\n';
        } // Автопарк уничтожен, но транспорт продолжает существовать.
        cout << "После уничтожения автопарка:\n";
        v1.print();
        v2.print();
        cout << "Объектов Vehicle: " << Vehicle::getCount() << '\n';
    } // Транспорт уничтожается только здесь.
    cout << "После уничтожения транспорта: " << Vehicle::getCount() << '\n';
    return 0;
}
```

## Результат работы программы

```text
=== 1. Композиция: Book и Chapter ===
Создана книга: Программирование на C++
Создана глава: Классы и объекты
Создана глава: Отношения между классами
Книга: Программирование на C++
Классы и объекты, страниц: 20
Отношения между классами, страниц: 15
Уничтожается книга: Программирование на C++
Уничтожена глава: Классы и объекты
Уничтожена глава: Отношения между классами
Книга и главы уничтожены.

=== 2. Агрегация: Fleet и Vehicle ===
Объектов Vehicle: 0
Создан транспорт: Toyota Camry
Создан транспорт: Hyundai Solaris
После создания транспорта: 2
Создан автопарк: Городской автопарк
Нельзя добавить пустой указатель.
Автопарк: Городской автопарк
Toyota Camry, год: 2020, номер: A123BC
Hyundai Solaris, год: 2022, номер: B456CD
Транспортных средств: 2
Уничтожен автопарк: Городской автопарк
После уничтожения автопарка:
Toyota Camry, год: 2020, номер: A123BC
Hyundai Solaris, год: 2022, номер: B456CD
Объектов Vehicle: 2
Уничтожен транспорт: Hyundai Solaris
Уничтожен транспорт: Toyota Camry
После уничтожения транспорта: 0
```
