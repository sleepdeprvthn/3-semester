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
