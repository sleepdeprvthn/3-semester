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
