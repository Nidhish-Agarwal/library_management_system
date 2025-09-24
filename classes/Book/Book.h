#pragma once
#include <iostream>
#include <string>

class Book
{
private:
    int id;
    std::string title;
    std::string author;
    bool isAvailable;

public:
    Book();
    Book(int id, const std::string &title, const std::string &author);

    void displayBook() const;
    std::string toString() const;
    static Book fromString(const std::string &data);

    int getId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    bool getAvailability() const;

    void setAvailability(bool status);
};