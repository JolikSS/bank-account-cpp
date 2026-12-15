#pragma once
#include <string>
#include "Account.hpp"

enum class AccountType // какой счет открыть
{
    Debit,  // дебетовый
    Credit, // кредитный
    Savings // вклад
};

class DebitAccount : public Account // дебетовый счет: нельзя снять больше, чем есть на балансе
{
public:
    DebitAccount(const std::string& name, const std::string& number); // конструктор: передает имя и номер в Account
    std::string getType() const override; // функция, которая возвращает название типа: "Дебетовый"
protected:
    void checkWithdraw(int amount) const override; // проверка снятия: сумма не больше баланса
};

class CreditAccount : public Account // кредитный счет: можно уйти в минус до лимита, на долг начисляются проценты
{
public:
    CreditAccount(const std::string& name, const std::string& number, int creditLimit = 50000, int yearPercent = 24); // конструктор: лимит и годовая ставка по долгу
    std::string getType() const override; // функция, которая возвращает название типа: "Кредитный"
    void monthlyUpdate() override; // в конце месяца начисляет проценты на долг
protected:
    void checkWithdraw(int amount) const override; // проверка снятия: баланс не должен уйти ниже -лимита
private:
    int creditLimit; // насколько можно уйти в минус
    int yearPercent; // годовая ставка по долгу, в процентах
};

class SavingsAccount : public Account // вклад: снимать нельзя, на остаток начисляются проценты
{
public:
    SavingsAccount(const std::string& name, const std::string& number, int yearPercent = 12); // конструктор: годовая ставка по вкладу
    std::string getType() const override; // функция, которая возвращает название типа: "Вклад"
    void monthlyUpdate() override; // в конце месяца начисляет проценты на остаток
protected:
    void checkWithdraw(int amount) const override; // снимать со вклада нельзя: всегда исключение
private:
    int yearPercent; // годовая ставка по вкладу, в процентах
};
