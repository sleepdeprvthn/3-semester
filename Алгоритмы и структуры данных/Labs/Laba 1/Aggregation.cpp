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
