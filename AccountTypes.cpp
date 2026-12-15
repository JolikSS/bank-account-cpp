#include "AccountTypes.hpp"
#include <stdexcept>

// Дебетовый счет

DebitAccount::DebitAccount(const std::string& name, const std::string& number)
    : Account(name, number) // сначала создается "базовая часть" объекта - сам Account
{
}

std::string DebitAccount::getType() const
{
    return "Дебетовый";
}

void DebitAccount::checkWithdraw(int amount) const
{
    if (amount > checkBalance()) // balance лежит в private у Account, поэтому берем его через публичный метод
    {
        throw std::runtime_error("Недостаточно средств");
    }
}

// Кредитный счет

CreditAccount::CreditAccount(const std::string& name, const std::string& number, int creditLimit, int yearPercent)
    : Account(name, number), creditLimit(creditLimit), yearPercent(yearPercent)
{
}

std::string CreditAccount::getType() const
{
    return "Кредитный";
}

void CreditAccount::checkWithdraw(int amount) const
{
    if (amount > checkBalance() + creditLimit) // можно снять все свои деньги и еще creditLimit сверху
    {
        throw std::runtime_error("Превышен кредитный лимит");
    }
}

void CreditAccount::monthlyUpdate()
{
    if (checkBalance() < 0) // проценты начисляются только на долг
    {
        int interest = checkBalance() * yearPercent / 100 / 12; // месячная доля годовой ставки; число отрицательное - долг растет
        applyInterest(interest);
    }
}

// Вклад

SavingsAccount::SavingsAccount(const std::string& name, const std::string& number, int yearPercent)
    : Account(name, number), yearPercent(yearPercent)
{
}

std::string SavingsAccount::getType() const
{
    return "Вклад";
}

void SavingsAccount::checkWithdraw(int amount) const
{
    (void)amount; // параметр не нужен: снимать нельзя при любой сумме
    throw std::runtime_error("Со вклада нельзя снимать деньги");
}

void SavingsAccount::monthlyUpdate()
{
    int interest = checkBalance() * yearPercent / 100 / 12; // месячная доля годовой ставки
    applyInterest(interest);
}
