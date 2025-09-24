#pragma once
#include <iostream>
#include <string>

class Transaction
{
private:
    int transactionId;
    int bookId;
    int memberId;
    std::string dateBorrowed;
    std::string dateReturned;

public:
    Transaction();
    Transaction(int transactionId, int bookId, int memberId, const std::string &dateBorrowed);

    // Methods
    void displayTransaction() const;
    std::string toString() const;
    static Transaction fromString(const std::string &data);

    // Getters
    int getTransactionID() const;
    int getMemberID() const;
    int getBookID() const;
    std::string getReturnedDate() const;

    // Setters
    void setReturnDate(std::string returnDate);
};