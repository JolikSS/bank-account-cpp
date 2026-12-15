#include "Bank.hpp"
#include <stdexcept>

// функция, которая создает счет нужного типа ("фабрика"): банку не нужно знать, как устроен каждый тип
static std::unique_ptr<Account> createAccount(AccountType type, const std::string& name, const std::string& number)
{
    if (type == AccountType::Credit)
    {
        return std::make_unique<CreditAccount>(name, number);
    }
    if (type == AccountType::Savings)
    {
        return std::make_unique<SavingsAccount>(name, number);
    }
    return std::make_unique<DebitAccount>(name, number);
}

Account& Bank::findAccount(const std::string& number)
{
    auto it = accounts.find(number);
    if (it == accounts.end())
    {
        throw std::runtime_error("Счет не найден");
    }

    return *it->second; // it->second - это unique_ptr, * - сам счет, на который он указывает
}

const Account& Bank::getAccount(const std::string& number) const
{
    auto it = accounts.find(number);
    if (it == accounts.end())
    {
        throw std::runtime_error("Счет не найден");
    }
    return *it->second;
}

void Bank::deposit(const std::string& number, int amount)
{
    findAccount(number).add(amount);
}

void Bank::withdraw(const std::string& number, int amount)
{
    findAccount(number).withdraw(amount);
}

void Bank::transfer(const std::string& sender, const std::string& recipient, int amount)
{
    if (sender == recipient)
    {
        throw std::invalid_argument("Нельзя переводить деньги на тот же счет");
    }
    if (amount < 10)
    {
        throw std::invalid_argument("Минимальная сумма для перевода 10 рублей");
    }

    Account& from = findAccount(sender); // находим счет отправителя
    Account& to = findAccount(recipient); // счет получателя
    from.withdraw(amount); // если снять нельзя (нет денег, лимит, вклад) - вылетит исключение и функция прервется
    to.add(amount);
}

std::vector<std::string> Bank::getAccountNumbers() const
{
    std::vector<std::string> numbers;
    for (const auto& [number, account] : accounts)
    {
        numbers.push_back(number);
    }
    return numbers;
}

Client& Bank::findClient(const std::string& clientId)
{
    auto it = clients.find(clientId);
    if (it == clients.end())
    {
        throw std::runtime_error("Клиент не найден");
    }

    return it->second;
}

const Client& Bank::getClient(const std::string& clientId) const
{
    auto it = clients.find(clientId);
    if (it == clients.end())
    {
        throw std::runtime_error("Клиент не найден");
    }
    return it->second;
}

std::string Bank::registerClient(const std::string& name)
{
    std::string clientId = "C-" + std::to_string(nextClientNumber);
    clients.emplace(clientId, Client(clientId, name));
    nextClientNumber++;
    return clientId;
}

std::string Bank::openAccount(const std::string& clientId, AccountType type)
{
    Client& client = findClient(clientId); // если клиента нет - исключение, счет не создается
    std::string number = "40817-" + std::to_string(nextNumber);
    accounts.emplace(number, createAccount(type, client.getName(), number)); // кладем в словарь счет нужного типа
    client.addAccount(number);
    nextNumber++;
    return number;
}

void Bank::clientTransfer(const std::string& clientId, const std::string& sender, const std::string& recipient, int amount)
{
    const Client& client = findClient(clientId);
    if (!client.owns(sender))
    {
        throw std::runtime_error("Это не ваш счет");
    }
    transfer(sender, recipient, amount);
}

void Bank::nextMonth()
{
    for (auto& [number, account] : accounts)
    {
        account->monthlyUpdate(); // полиморфизм: у каждого типа счета вызывается своя версия
    }
}
