#pragma once
#include <string>
#include <map>
#include <memory>
#include <vector>
#include "Account.hpp"
#include "AccountTypes.hpp"
#include "Client.hpp"

class Bank
{
private:
    // словарь счетов: номер -> указатель на счет.
    // Указатель нужен для полиморфизма: в map<string, Account> наследник "обрезался" бы до Account
    std::map<std::string, std::unique_ptr<Account>> accounts;
    int nextNumber = 1001; // счетчик для номера следующего счета
    Account& findAccount(const std::string& number); // функция для поиска счета по номеру (для изменения)
    std::map<std::string, Client> clients; // словарь клиентов
    int nextClientNumber = 1001; // счетчик для номера следующего клиента
    Client& findClient(const std::string& clientId); // поиск клиента для изменения
    // "фабрика": функция, которая создает счет нужного типа; static - потому что ей не нужны поля банка
    static std::unique_ptr<Account> createAccount(AccountType type, const std::string& name, const std::string& number);

public:
    std::string openAccount(const std::string& clientId, AccountType type = AccountType::Debit); // функция для открытия счета нужного типа клиенту по его номеру
    void deposit(const std::string& number, int amount); // функция для пополнения счета по номеру
    void withdraw(const std::string& number, int amount); // функция для снятия денег со счета по номеру
    void transfer(const std::string& sender, const std::string& recipient, int amount); // функция для перевода денег с одного счета на другой
    const Account& getAccount(const std::string& number) const; // функция, чтобы посмотреть счет по номеру (без права изменять)
    std::vector<std::string> getAccountNumbers() const; // функция, которая возвращает номера всех счетов в порядке открытия
    std::string registerClient(const std::string& name); // функция для регистрации клиентов
    const Client& getClient(const std::string& clientId) const; // функция, чтобы посмотреть клиента
    void clientTransfer(const std::string& clientId, const std::string& sender, const std::string& recipient, int amount); // перевод от имени клиента, только со своего счета
    void nextMonth(); // функция, которая заканчивает месяц: у каждого счета вызывается monthlyUpdate
};
