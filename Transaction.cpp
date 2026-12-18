#include "Transaction.hpp"

Transaction::Transaction(TransactionType type, int amount, int balanceAfter)
    : type(type), amount(amount), balanceAfter(balanceAfter)
{
}

TransactionType Transaction::getType() const
{
    return type;
}

int Transaction::getAmount() const
{
    return amount;
}

int Transaction::getBalanceAfter() const
{
    return balanceAfter;
}

std::string Transaction::getTypeName() const
{
    if (type == TransactionType::Deposit)
    {
        return "Пополнение";
    }
    if (type == TransactionType::Withdrawal)
    {
        return "Снятие";
    }
    return "Проценты";
}
