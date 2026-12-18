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
