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
