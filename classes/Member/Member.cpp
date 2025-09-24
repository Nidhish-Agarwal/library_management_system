#include "Member.h"
#include <sstream>

// Constructors
Member::Member()
    : memberId(0), name(""), email("") {}

Member::Member(int memberId, const std::string &name, const std::string &email)
    : memberId(memberId), name(name), email(email) {}

// Methods
void Member::displayMember() const
{
    std::cout << "ID: " << memberId
              << " | Name: " << name
              << " | Email: " << email
              << std::endl;
}

std::string Member::toString() const
{
    return std::to_string(memberId) + "," + name + "," + email;
}

Member Member::fromString(const std::string &data)
{
    Member m;
    std::stringstream ss(data);
    std::string temp;

    std::getline(ss, temp, ',');
    m.memberId = std::stoi(temp);
    std::getline(ss, m.name, ',');
    std::getline(ss, m.email, ',');

    return m;
}

// Getters
int Member::getMemberId() const
{
    return memberId;
}

std::string Member::getName() const
{
    return name;
}

std::string Member::getEmail() const
{
    return email;
}
