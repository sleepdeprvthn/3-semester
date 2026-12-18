# Лабораторная работа № 4. Односвязный и двусвязный списки

**Вариант 6, средний уровень**

## Задание

Вывести элементы односвязного списка через один. Для двусвязного списка реализовать циклический сдвиг влево на k позиций.

## Запуск в PowerShell

```powershell
g++ -std=c++17 main.cpp -o main.exe
.\main.exe
```

## SinglyList.h

```cpp
#pragma once
#include <iostream>
#include <stdexcept>

class SinglyList {
    struct Node {
        int value;
        Node* next;
    };
    Node* head = nullptr;
    Node* tail = nullptr;

public:
    SinglyList() = default;
    // Два списка не должны освобождать одни и те же узлы.
    SinglyList(const SinglyList&) = delete;
    SinglyList& operator=(const SinglyList&) = delete;

    ~SinglyList() {
        while (head) pop_front();
    }

    void push_front(int value) {
        head = new Node{value, head};
        if (!tail) tail = head;
    }

    void push_back(int value) {
        Node* node = new Node{value, nullptr};
        if (tail) tail->next = node;
        else head = node;
        tail = node;
    }

    void pop_front() {
        if (!head) throw std::out_of_range("Список пуст");
        Node* old = head;
        head = head->next;
        delete old;
        if (!head) tail = nullptr;
    }

    // При step = 2 выводим первый, третий, пятый элементы.
    void print(int step = 1) const {
        if (step < 1) throw std::invalid_argument("Неверный шаг");
        Node* current = head;
        while (current) {
            std::cout << current->value << ' ';
            for (int i = 0; i < step && current; ++i)
                current = current->next;
        }
        std::cout << '\n';
    }
};
```

## DoublyList.h

```cpp
#pragma once
#include <iostream>
#include <stdexcept>

class DoublyList {
    struct Node {
        int value;
        Node* prev;
        Node* next;
    };
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;

public:
    DoublyList() = default;
    DoublyList(const DoublyList&) = delete;
    DoublyList& operator=(const DoublyList&) = delete;

    ~DoublyList() {
        while (head) pop_front();
    }

    void push_front(int value) {
        Node* node = new Node{value, nullptr, head};
        if (head) head->prev = node;
        else tail = node;
        head = node;
        ++size;
    }

    void push_back(int value) {
        Node* node = new Node{value, tail, nullptr};
        if (tail) tail->next = node;
        else head = node;
        tail = node;
        ++size;
    }

    void pop_front() {
        if (!head) throw std::out_of_range("Список пуст");
        Node* old = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete old;
        --size;
    }

    void pop_back() {
        if (!tail) throw std::out_of_range("Список пуст");
        Node* old = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete old;
        --size;
    }

    void rotateLeft(int k) {
        if (size < 2) return;
        k %= size; // Полный оборот порядок не меняет.
        if (k < 0) k += size;
        if (k == 0) return;

        Node* newHead = head;
        for (int i = 0; i < k; ++i) newHead = newHead->next;
        Node* newTail = newHead->prev;

        // Соединяем старые концы и разрываем цепочку перед новой головой.
        tail->next = head;
        head->prev = tail;
        head = newHead;
        tail = newTail;
        head->prev = nullptr;
        tail->next = nullptr;
    }

    void print() const {
        for (Node* p = head; p; p = p->next) std::cout << p->value << ' ';
        std::cout << '\n';
    }

    void printReverse() const {
        for (Node* p = tail; p; p = p->prev) std::cout << p->value << ' ';
        std::cout << '\n';
    }
};
```

## main.cpp

```cpp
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
```

## Результат работы

```text
1. Односвязный список
1 2 3 4 5 
Через один: 1 3 5 
После pop_front: 2 3 4 5 

2. Двусвязный список
1 2 3 4 5 
После rotateLeft(2): 3 4 5 1 2 
В обратном порядке: 2 1 5 4 3 
После удаления с обоих концов: 4 5 1 
```

## Сложность операций

Создание пустого списка, push_front, push_back, pop_front и pop_back двусвязного списка занимают O(1). Вывод и уничтожение списков требуют O(n). Сдвиг rotateLeft проходит k позиций после нормализации шага по модулю длины. В худшем случае это O(n) времени и O(1) дополнительной памяти.

## Контрольные вопросы

**1. Чем связный список отличается от динамического массива?**

В массиве элементы расположены подряд. В списке каждый узел содержит данные и адрес следующего узла, поэтому элементы могут находиться в разных участках памяти.

**2. Какие операции в односвязном списке выполняются за O(1)?**

Добавление и удаление в начале выполняются за O(1). При наличии tail добавление в конец тоже занимает O(1).

**3. Почему удаление из конца односвязного списка требует O(n) времени?**

Чтобы назначить новый хвост, нужно найти предпоследний узел. В односвязном списке нет ссылки назад, поэтому приходится идти от головы.

**4. Какие преимущества даёт хранение указателя tail в односвязном списке?**

tail даёт прямой доступ к последнему узлу. Новый элемент можно присоединить за O(1) без прохода по списку.

**5. Чем двусвязный список отличается от односвязного?**

Узел двусвязного списка содержит next и prev. Это позволяет переходить к обоим соседям и обходить список с любого конца.

**6. Какие операции в двусвязном списке выполняются быстрее, чем в односвязном?**

При наличии tail удаление последнего узла занимает O(1). Известный внутренний узел тоже можно удалить за O(1), поскольку его предшественник доступен через prev.

**7. Что такое «голова» (head) и «хвост» (tail) списка?**

head хранит адрес первого узла, tail хранит адрес последнего. В пустом списке оба указателя равны nullptr.

**8. Как удалить узел из середины односвязного списка?**

Найти предыдущий узел, сохранить адрес удаляемого узла и направить next предшественника на следующий узел. Затем освободить удаляемый узел через delete.

**9. Как удалить узел из середины двусвязного списка? Почему это проще?**

Нужно соединить предыдущий узел со следующим в обоих направлениях и освободить текущий узел. Ссылка prev избавляет от поиска предшественника.

**10. Что произойдёт, если забыть обновить tail при удалении?**

Если удалить последний узел и не изменить tail, он будет указывать на освобождённую память. Следующая вставка через этот адрес может привести к неопределённому поведению.

**11. Как реализовать реверс односвязного списка?**

При обходе сохраняют следующий узел, затем направляют next текущего узла на предыдущий. После прохода старая голова становится хвостом, а последний обработанный узел становится головой.

**12. Как обнаружить цикл в связном списке?**

В алгоритме Флойда один указатель движется на один шаг, другой на два. Если они встретятся после начала движения, есть цикл. Достижение конца означает отсутствие цикла.

**13. В каких случаях стоит использовать список вместо массива?**

Списки удобны при частой вставке и удалении в известных позициях. Массив удобнее при частом доступе по индексу.

**14. Какая дополнительная память требуется для каждого узла списка?**

Односвязный узел хранит один дополнительный указатель, двусвязный хранит два. Фактический размер узла зависит также от выравнивания полей.

**15. Почему доступ по индексу в списке имеет сложность O(n)?**

Адрес произвольного узла нельзя вычислить по индексу. Приходится переходить по ссылкам, и в худшем случае число переходов пропорционально длине списка.

