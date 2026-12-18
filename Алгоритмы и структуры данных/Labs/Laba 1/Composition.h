#pragma once
#include <string>
#include <vector>

class Chapter {
private:
    std::string title;
    int pages;

public:
    Chapter(const std::string& title, int pages);
    ~Chapter();
    void print() const;
};

class Book {
private:
    std::string title;
    std::vector<Chapter> chapters; // Книга владеет главами (композиция)

public:
    Book(const std::string& title);
    ~Book();
    void addChapter(const std::string& title, int pages);
    void print() const;
};
