#include <iostream>
#include <windows.h>
#include <utility>
#include "Vector.h"

using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);

    Vector<int> a(3, 5);
    a.push_back(8);
    a.push_back(5);
    a.push_back(9);
    a.print();

    a.pop_back();
    cout << "После pop_back: ";
    a.print();

    cout << "Индекс 8: " << a.find(8) << endl;
    cout << "Индекс 9: " << a.find(9) << endl;

    Vector<int> b(a);
    Vector<int> c;
    c = a;

    a.removeAll(5);
    cout << "После removeAll(5): ";
    a.print();

    cout << "Копия: ";
    b.print();

    cout << "После присваивания: ";
    c.print();

    Vector<int> d(move(b));
    c = move(d);

    cout << "После перемещения в c: ";
    c.print();

    cout << "Источники после перемещения: " << endl;
    b.print();
    d.print();

    try {
        b.pop_back();
    } catch (const out_of_range& error) {
        cout << error.what() << endl;
    }

    return 0;
}
