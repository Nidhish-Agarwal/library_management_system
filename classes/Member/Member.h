#pragma once
#include <iostream>
#include <string>

class Member
{
private:
    int memberId;
    std::string name;
    std::string email;

public:
    Member();
    Member(int memberId, const std::string &name, const std::string &email);

    // Methods
    void displayMember() const;
    std::string toString() const;
    static Member fromString(const std::string &data);

    // Getters
    int getMemberId() const;
    std::string getName() const;
    std::string getEmail() const;
};