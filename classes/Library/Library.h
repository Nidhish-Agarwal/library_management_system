#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "../Book/Book.h"
#include "../Member/Member.h"
#include "../Transaction/Transaction.h"

class Library
{
private:
    std::vector<Book> books;
    std::vector<Member> members;
    std::vector<Transaction> transactions;
    std::string bookFile;
    std::string memberFile;
    std::string transactionFile;

public:
    Library(const std::string &bookFile, const std::string &memberFile, const std::string &TransactionFile);

    // Core Functions

    // Members
    void addMember();
    void viewAllMembers() const;
    bool memberExists(int memberId) const;

    // Books
    void addBook();
    void viewAllBooks() const;
    void searchBook() const;

    // Transactions
    void borrowBook(int memberId);
    void returnBook(int memberId);
    void viewMemberTransactions(int memberId) const;
    void viewAllTransactions() const;

    // Save/Load data
    void loadData();
    void saveBooks() const;
    void saveTransactions() const;
    void saveMembers() const;
    void saveData() const;
};
