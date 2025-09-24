#include "Transaction.h"
#include <sstream>

// Constructors

Transaction::Transaction()
    : transactionId(0), bookId(0), memberId(0), dateBorrowed(""), dateReturned("") {}

Transaction::Transaction(int transactionId, int bookId, int memberId, const std::string &dateBorrowed)
    : transactionId(transactionId), bookId(bookId), memberId(memberId), dateBorrowed(dateBorrowed), dateReturned("") {};

// Methods
void Transaction::displayTransaction() const
{
    std::cout << "ID: " << transactionId
              << " | BookID: " << bookId
              << " | MemberID: " << memberId
              << " | Date Borrowed: " << dateBorrowed
              << " | Date Returned: " << dateReturned
              << std::endl;
}

std::string Transaction::toString() const
{
    return std::to_string(transactionId) + "," + std::to_string(bookId) + "," + std::to_string(memberId) + "," + dateBorrowed + "," + dateReturned;
}

Transaction Transaction::fromString(const std::string &data)
{
    Transaction t;
    std::stringstream ss(data);
    std::string temp;

    std::getline(ss, temp, ',');
    t.transactionId = std::stoi(temp);
    std::getline(ss, temp, ',');
    t.bookId = std::stoi(temp);
    std::getline(ss, temp, ',');
    t.memberId = std::stoi(temp);
    std::getline(ss, t.dateBorrowed, ',');
    std::getline(ss, t.dateReturned, ',');

    return t;
}

// Getters

int Transaction::getTransactionID() const
{
    return transactionId;
}

int Transaction::getMemberID() const
{
    return memberId;
}

int Transaction::getBookID() const
{
    return bookId;
}

std::string Transaction::getReturnedDate() const
{
    return dateReturned;
}

// Setters
void Transaction::setReturnDate(std::string returnDate)
{
    dateReturned = returnDate;
}
