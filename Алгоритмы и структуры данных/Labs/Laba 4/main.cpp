#include <iostream>
#include <windows.h>
#include "SinglyList.h"
#include "DoublyList.h"

using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);

    SinglyList<int> a;
    a.push_front(1);
    for (int i = 2; i <= 5; i++) {
        a.push_back(i);
    }

    cout << "Односвязный список: ";
    a.print();
    cout << "Через один: ";
    a.printEverySecond();
    a.pop_front();
    cout << "После pop_front: ";
    a.print();

    DoublyList<int> b;
    b.push_front(1);
    for (int i = 2; i <= 5; i++) {
        b.push_back(i);
    }

    cout << "\nДвусвязный список: ";
    b.print();
    b.rotateLeft(2);
    cout << "После сдвига: ";
    b.print();
    cout << "В обратном порядке: ";
    b.printReverse();

    b.pop_front();
    b.pop_back();
    cout << "После удаления с обоих концов: ";
    b.print();

    return 0;
}
