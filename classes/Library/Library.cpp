#include "Library.h"
#include <fstream>
#include <ctime>
#include <limits>
#include <windows.h>
#undef max
#undef min

// Constructor
Library::Library(const std::string &bookFile, const std::string &memberFile, const std::string &TransactionFile)
    : bookFile(bookFile), memberFile(memberFile), transactionFile(TransactionFile)
{
    loadData();
}

// Loading Data
void Library::loadData()
{
    std::ifstream inBooks(bookFile);
    std::ifstream inMembers(memberFile);
    std::ifstream inTransactions(transactionFile);

    if (inBooks.is_open())
    {
        books.clear();
        std::string line;

        while (std::getline(inBooks, line))
        {
            books.push_back(Book::fromString(line));
        }
        inBooks.close();
    }

    if (inMembers.is_open())
    {
        members.clear();
        std::string line;

        while (std::getline(inMembers, line))
        {
            members.push_back(Member::fromString(line));
        }
        inMembers.close();
    }

    if (inTransactions.is_open())
    {
        transactions.clear();
        std::string line;

        while (std::getline(inTransactions, line))
        {
            transactions.push_back(Transaction::fromString(line));
        }
        inTransactions.close();
    }
}

void Library::saveBooks() const
{
    std::ofstream file(bookFile);

    if (!file.is_open())
    {
        std::cerr << "Error: cannot open file " << bookFile << std::endl;
    }

    for (auto &b : books)
    {
        file << b.toString() << std::endl;
    }
}

void Library::saveTransactions() const
{
    std::ofstream file(transactionFile);

    if (!file.is_open())
    {
        std::cerr << "Error: cannot open file " << transactionFile << std::endl;
    }

    for (auto &t : transactions)
    {
        file << t.toString() << std::endl;
    }
}

void Library::saveMembers() const
{
    std::ofstream file(memberFile);

    if (!file.is_open())
    {
        std::cerr << "Error: cannot open file " << memberFile << std::endl;
    }

    for (auto &m : members)
    {
        file << m.toString() << std::endl;
    }
}

void Library::saveData() const
{
    saveBooks();
    saveMembers();
    saveTransactions();
};

// Core Functions

// Members
void Library::addMember()
{
    system("cls");
    std::string name;
    std::string email;
    int memberId = members.size() + 1;
    std::cout << "-------REGISTER MEMBER--------\n";
    std::cout << "Name: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, name);
    std::cout << "Email: ";
    std::cin >> email;

    members.emplace_back(memberId, name, email);
    saveMembers();

    std::cout << "\n Successfully added the member.\n";
    Sleep(2000);
}

void Library::viewAllMembers() const
{
    std::cout << "\n--- Members of Library -----\n"
              << std::endl;
    for (auto &m : members)
    {
        m.displayMember();
    }
    Sleep(2000);
}

bool Library::memberExists(int memberId) const
{
    for (auto &m : members)
    {
        if (m.getMemberId() == memberId)
            return true;
    }
    return false;
}

// Books
void Library::addBook()
{
    std::string title, author;
    int bookId = books.size() + 1;

    system("cls");

    std::cout << "-------ADD BOOK--------\n";
    std::cout << "Title: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, title);
    std::cout << "Author: ";
    std::getline(std::cin, author);

    books.emplace_back(bookId, title, author);
    saveBooks();

    std::cout << "\nAdded the book successfully.\n";
    Sleep(2000);
}

void Library::viewAllBooks() const
{
    system("cls");
    std::cout << "\n---- Books of Library ----\n"
              << std::endl;
    for (auto &b : books)
    {
        b.displayBook();
    }
    Sleep(2000);
}

void Library::searchBook() const
{
    std::cout << "Currently unavialble" << std::endl;
}

// Transactions
void Library::borrowBook(int memberId)
{
    viewAllBooks();
    int bookID;
    std::cout << "Enter the Book ID you want to borrow: ";
    std::cin >> bookID;

    for (auto &b : books)
    {
        if (b.getId() == bookID)
        {
            if (!b.getAvailability())
            {
                std::cout << "Book is currently not available.\n"
                          << std::endl;
                return;
            }

            b.setAvailability(false);

            int transID = transactions.size() + 1;

            time_t now = time(0);
            std::string dateBorrowed = ctime(&now);
            dateBorrowed.pop_back();

            transactions.emplace_back(transID, bookID, memberId, dateBorrowed);

            saveBooks();
            saveTransactions();

            std::cout << "Book Borrowed successfully.\n"
                      << std::endl;

            return;
        }
    }

    std::cout << "The selected book does not exist.\n"
              << std::endl;
}

void Library::returnBook(int memberId)
{
    system("cls");
    std::cout << "Your borrowed books:\n";
    bool found = false;

    for (auto &t : transactions)
    {
        if (t.getMemberID() == memberId && t.getReturnedDate().empty())
        {
            t.displayTransaction();
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "No borrowed books found.\n";
        return;
    }

    int transactionId;
    std::cout << "Enter Transaction ID to return book: ";
    std::cin >> transactionId;

    for (auto &t : transactions)
    {
        if (t.getTransactionID() == transactionId && t.getMemberID() == memberId && t.getReturnedDate().empty())
        {
            time_t now = time(0);
            std::string returnDate = ctime(&now);
            returnDate.pop_back();

            t.setReturnDate(returnDate);

            for (auto &b : books)
            {
                if (b.getId() == t.getBookID())
                {
                    b.setAvailability(true);
                }
            }

            saveBooks();
            saveTransactions();

            std::cout << "Book returned successfully.\n";

            return;
        }
    }

    std::cout << "Invalid Transaction ID.\n"
              << std::endl;
}

void Library::viewMemberTransactions(int memberId) const
{
    std::cout << "Your Transactions:\n";
    bool found = false;
    for (auto &t : transactions)
    {
        if (t.getMemberID() == memberId)
        {
            found = true;
            t.displayTransaction();
        }
    }

    if (!found)
    {
        std::cout << "No Transactions found.\n";
    }
}

void Library::viewAllTransactions() const
{
    std::cout << "All Transactions:\n";
    for (auto &t : transactions)
    {
        t.displayTransaction();
    }

    Sleep(2000);
}