#pragma once
#include <string>
#include <vector>
#include "Transaction.hpp"

// Базовый класс для всех типов счетов. Общее (номер, владелец, баланс, история) хранится здесь,
// а правила снятия и начисление процентов каждый тип счета задает сам.
class Account
{
private:
    int balance = 0; // баланс
    std::string name; // имя владельца
    std::string number; // номер счета
    std::vector<Transaction> history; // история счета
public:
    static constexpr int MIN_AMOUNT = 10; // минимальная сумма операции; static - одна на весь класс, а не своя у каждого счета
    Account(const std::string& name, const std::string& number); // конструктор - задает имя владельца и номер счета
    virtual ~Account() = default; // виртуальный деструктор: счета удаляются через указатель на Account
    void withdraw(int amount); // функция для снятия денег с баланса (общий порядок для всех счетов)
    void add(int amount); // функция для пополнения баланса
    int checkBalance() const; // функция для проверки баланса
    const std::string& getName() const; // функция, чтобы узнать имя владельца
    const std::string& getNumber() const; // функция, чтобы узнать номер счета
    const std::vector<Transaction>& getHistory() const; // функция, чтобы посмотреть историю
    virtual std::string getType() const = 0; // название типа счета - у каждого наследника свое
    virtual void monthlyUpdate() {} // что происходит в конце месяца; по умолчанию ничего
protected:
    virtual void checkWithdraw(int amount) const = 0; // проверка снятия: каждый тип счета решает сам; бросает исключение, если нельзя
    void applyInterest(int amount); // начисление процентов: меняет баланс и пишет операцию в историю
};
