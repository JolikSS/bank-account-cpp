#pragma once
#include <string>

enum class TransactionType // тип операции
{
    Deposit,    // пополнение
    Withdrawal, // снятие
    Interest    // начисление процентов
};

// Одна запись в истории счета. Поля закрыты, а сеттеров нет:
// запись создается один раз в конструкторе, и изменить ее потом нельзя.
class Transaction
{
private:
    TransactionType type; // тип операции
    int amount; // сумма операции
    int balanceAfter; // баланс после операции
public:
    Transaction(TransactionType type, int amount, int balanceAfter); // конструктор - задает тип, сумму и баланс после операции
    TransactionType getType() const; // функция, чтобы узнать тип операции
    int getAmount() const; // функция, чтобы узнать сумму операции
    int getBalanceAfter() const; // функция, чтобы узнать баланс после операции
    std::string getTypeName() const; // функция, которая возвращает тип операции словом: "Пополнение", "Снятие" или "Проценты"
};
