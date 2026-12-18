#include "SinglyList.h"
#include "DoublyList.h"
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    cout << "1. Односвязный список\n";
    SinglyList a;
    a.push_front(1);
    for (int i = 2; i <= 5; ++i) a.push_back(i);
    a.print();
    cout << "Через один: ";
    a.print(2);
    a.pop_front();
    cout << "После pop_front: ";
    a.print();

    cout << "\n2. Двусвязный список\n";
    DoublyList b;
    b.push_front(1);
    for (int i = 2; i <= 5; ++i) b.push_back(i);
    b.print();
    b.rotateLeft(2);
    cout << "После rotateLeft(2): ";
    b.print();
    cout << "В обратном порядке: ";
    b.printReverse();
    b.pop_front();
    b.pop_back();
    cout << "После удаления с обоих концов: ";
    b.print();
}
