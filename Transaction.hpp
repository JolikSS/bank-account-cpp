#pragma once

enum class TransactionType // тип операции
{
    Deposit,    // пополнение
    Withdrawal, // снятие
    Interest    // начисление процентов
};

struct Transaction // одна запись в истории счета
{
    TransactionType type; // тип операции
    int amount; // сумма операции
    int balanceAfter; // баланс после операции
};
