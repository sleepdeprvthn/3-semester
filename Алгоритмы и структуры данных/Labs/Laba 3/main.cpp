#include "Vector.h"
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    Vector<int> a(3, 5);
    a.print();
    a.push_back(8);
    a.push_back(5);
    a.push_back(9);
    a.print();
    a.pop_back();
    cout << "После pop_back: ";
    a.print();
    cout << "Индекс 8: " << a.find(8) << ", индекс 9: " << a.find(9) << '\n';

    Vector<int> b(a);
    Vector<int> c;
    c = a;
    c = c;
    a.removeAll(5);
    cout << "После removeAll(5): ";
    a.print();
    cout << "Копия: ";
    b.print();
    cout << "После присваивания и самоприсваивания: ";
    c.print();

    Vector<int> d(std::move(b));
    c = std::move(d);
    cout << "После перемещения в c: ";
    c.print();
    cout << "Источники b и d: ";
    b.print();
    d.print();

    try { cout << a[1]; }
    catch (const out_of_range& e) { cout << e.what() << '\n'; }
    try { b.pop_back(); }
    catch (const out_of_range& e) { cout << e.what() << '\n'; }
}
