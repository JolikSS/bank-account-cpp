#include "Account.hpp"
#include <stdexcept>

Account::Account(const std::string& name, const std::string& number) // конструктор
{
    Account::name = name;
    Account::number = number;
}

void Account::withdraw(int amount) // общий порядок снятия для всех типов счетов ("шаблонный метод")
{
    if (amount < MIN_AMOUNT)
    {
        throw std::invalid_argument("Минимальная сумма для снятия денег 10р");
    }
    checkWithdraw(amount); // проверка конкретного типа счета; если снимать нельзя - бросит исключение
    balance -= amount;
    history.push_back(Transaction{TransactionType::Withdrawal, amount, balance});
}

void Account::add(int amount)
{
    if (amount < MIN_AMOUNT)
    {
        throw std::invalid_argument("Минимальная сумма для пополнения 10 рублей");
    }
    balance += amount;
    history.push_back(Transaction{TransactionType::Deposit, amount, balance});
}

void Account::applyInterest(int amount)
{
    if (amount == 0)
    {
        return; // проценты не набежали - ничего не пишем в историю
    }
    balance += amount; // amount может быть отрицательным: проценты по долгу на кредитном счете
    history.push_back(Transaction{TransactionType::Interest, amount, balance});
}

int Account::checkBalance() const
{
    return balance;
}

const std::string& Account::getName() const
{
    return name;
}

const std::string& Account::getNumber() const
{
    return number;
}

const std::vector<Transaction>& Account::getHistory() const
{
    return history;
}
