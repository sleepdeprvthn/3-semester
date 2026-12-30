# Лабораторная работа № 4. Односвязный и двусвязный списки

**Вариант 6, средний уровень**

## Задание

Реализовать шаблонный односвязный список с добавлением в начало и конец, удалением первого элемента и выводом элементов через один. Реализовать двусвязный список и циклический сдвиг влево.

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

template <typename T>
class SinglyList {
private:
    struct Node {
        T value;
        Node* next;
    };

    Node* head = nullptr;
    Node* tail = nullptr;

public:
    SinglyList() {}

    // запрещаем поверхностное копирование указателей
    SinglyList(const SinglyList&) = delete;
    SinglyList& operator=(const SinglyList&) = delete;

    ~SinglyList() {
        while (head != nullptr) {
            pop_front();
        }
    }

    void push_front(const T& value) {
        Node* node = new Node{value, head};
        head = node;

        if (tail == nullptr) {
            tail = node;
        }
    }

    void push_back(const T& value) {
        Node* node = new Node{value, nullptr};

        if (tail == nullptr) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
    }

    void pop_front() {
        if (head == nullptr) {
            throw std::out_of_range("Список пуст");
        }

        Node* old = head;
        head = head->next;
        delete old;

        if (head == nullptr) {
            tail = nullptr;
        }
    }

    void print() const {
        Node* p = head;
        while (p != nullptr) {
            std::cout << p->value << " ";
            p = p->next;
        }
        std::cout << std::endl;
    }

    void printEverySecond() const {
        Node* p = head;
        while (p != nullptr) {
            std::cout << p->value << " ";
            p = p->next;
            if (p != nullptr) {
                p = p->next;
            }
        }
        std::cout << std::endl;
    }
};
```

## DoublyList.h

```cpp
#pragma once
#include <iostream>
#include <stdexcept>

template <typename T>
class DoublyList {
private:
    struct Node {
        T value;
        Node* prev;
        Node* next;
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;

public:
    DoublyList() {}

    DoublyList(const DoublyList&) = delete;
    DoublyList& operator=(const DoublyList&) = delete;

    ~DoublyList() {
        while (head != nullptr) {
            pop_front();
        }
    }

    void push_front(const T& value) {
        Node* node = new Node{value, nullptr, head};

        if (head == nullptr) {
            tail = node;
        } else {
            head->prev = node;
        }
        head = node;
        size++;
    }

    void push_back(const T& value) {
        Node* node = new Node{value, tail, nullptr};

        if (tail == nullptr) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
        size++;
    }

    void pop_front() {
        if (head == nullptr) {
            throw std::out_of_range("Список пуст");
        }

        Node* old = head;
        head = head->next;
        delete old;

        if (head == nullptr) {
            tail = nullptr;
        } else {
            head->prev = nullptr;
        }
        size--;
    }

    void pop_back() {
        if (tail == nullptr) {
            throw std::out_of_range("Список пуст");
        }

        Node* old = tail;
        tail = tail->prev;
        delete old;

        if (tail == nullptr) {
            head = nullptr;
        } else {
            tail->next = nullptr;
        }
        size--;
    }

    void rotateLeft(int k) {
        if (size < 2 || k <= 0) {
            return;
        }
        k %= size;

        // переносим первый узел в конец k раз
        for (int i = 0; i < k; i++) {
            Node* first = head;
            head = head->next;
            head->prev = nullptr;

            first->next = nullptr;
            first->prev = tail;
            tail->next = first;
            tail = first;
        }
    }

    void print() const {
        Node* p = head;
        while (p != nullptr) {
            std::cout << p->value << " ";
            p = p->next;
        }
        std::cout << std::endl;
    }

    void printReverse() const {
        Node* p = tail;
        while (p != nullptr) {
            std::cout << p->value << " ";
            p = p->prev;
        }
        std::cout << std::endl;
    }
};
```

## main.cpp

```cpp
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
```

## Результат работы

```text
Односвязный список: 1 2 3 4 5 
Через один: 1 3 5 
После pop_front: 2 3 4 5 

Двусвязный список: 1 2 3 4 5 
После сдвига: 3 4 5 1 2 
В обратном порядке: 2 1 5 4 3 
После удаления с обоих концов: 4 5 1
```

## Сложность операций

Оценки для простых типов, например int.

| Операция | Время |
| --- | --- |
| Конструкторы | O(1) |
| push_front, push_back | O(1) |
| pop_front | O(1) |
| pop_back (двусвязный) | O(1) |
| print, printEverySecond, printReverse | O(n) |
| rotateLeft | O(k % n), после проверки n и k, не более O(n) |
| Деструкторы | O(n) |

rotateLeft принимает неотрицательное количество позиций; отрицательный шаг оставляет список без изменений. Узлы не пересоздаются.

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
