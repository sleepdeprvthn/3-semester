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
