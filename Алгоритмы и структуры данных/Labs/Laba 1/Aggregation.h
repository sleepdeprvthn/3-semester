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
