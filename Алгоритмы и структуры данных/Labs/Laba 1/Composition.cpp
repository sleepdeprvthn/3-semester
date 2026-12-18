#include "Composition.h"
#include <iostream>
using namespace std;

Chapter::Chapter(const string& title, int pages) {
    this->title = title;
    this->pages = pages;
    cout << "Создана глава: " << title << '\n';
}

Chapter::~Chapter() {
    cout << "Уничтожена глава: " << title << '\n';
}

void Chapter::print() const {
    cout << title << ", страниц: " << pages << '\n';
}

Book::Book(const string& title) {
    this->title = title;
    // Резервируем место для двух глав демонстрационного примера.
    chapters.reserve(2);
    cout << "Создана книга: " << title << '\n';
}

Book::~Book() {
    cout << "Уничтожается книга: " << title << '\n';
    // vector сам уничтожит все главы после тела деструктора.
}

void Book::addChapter(const string& title, int pages) {
    // Создаём главу непосредственно внутри вектора.
    chapters.emplace_back(title, pages);
}

void Book::print() const {
    cout << "Книга: " << title << '\n';
    for (const Chapter& chapter : chapters) {
        chapter.print();
    }
}
