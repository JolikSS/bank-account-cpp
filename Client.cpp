#include "Client.hpp"

Client::Client(const std::string& id, const std::string& name) : id(id), name(name){}
const std::string& Client::getId() const
{
    return id;
}

const std::string& Client::getName() const
{
    return name;
}

const std::vector<std::string>& Client::getAccountNumbers() const
{
    return accountNumbers;
}

void Client::addAccount(const std::string& number)
{
    accountNumbers.push_back(number);
}

bool Client::owns(const std::string& number) const
{
    for (const std::string& accountNumber : accountNumbers)
    {
        if (accountNumber == number)
        {
            return true;
        }
    }
    return false;
}