#include "Book.h"
#include <sstream>

// Constructors
Book::Book() : id(0), title(""), author(""), isAvailable(true) {}

Book::Book(int id, const std::string &title, const std::string &author)
    : id(id), title(title), author(author), isAvailable(true) {}

// Methods
void Book::displayBook() const
{
    std::cout << "ID: " << id
              << " | Title: " << title
              << " | Author: " << author
              << " Available: " << (isAvailable ? "Yes" : "No")
              << std::endl;
}

std::string Book::toString() const
{
    return std::to_string(id) + "," + title + "," + author + "," + (isAvailable ? "1" : "0");
}

Book Book::fromString(const std::string &data)
{
    Book b;
    std::stringstream ss(data);
    std::string temp;

    std::getline(ss, temp, ',');
    b.id = std::stoi(temp);
    std::getline(ss, b.title, ',');
    std::getline(ss, b.author, ',');
    std::getline(ss, temp, ',');
    b.isAvailable = (temp == "1");

    return b;
}

// Getters
int Book::getId() const
{
    return id;
}

std::string Book::getAuthor() const
{
    return author;
}

std::string Book::getTitle() const
{
    return title;
}

bool Book::getAvailability() const
{
    return isAvailable;
}

// Setters
void Book::setAvailability(bool status)
{
    isAvailable = status;
}