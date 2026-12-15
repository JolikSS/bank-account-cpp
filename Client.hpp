#pragma once
#include <string>
#include <vector>

class Client
{
private:
    std::string id; // номер клиента
    std::string name; // имя клиента
    std::vector<std::string> accountNumbers; // номера счетов клиента
public:
    Client(const std::string& id, const std::string& name); // конструктор задает номер и имя клиента
    const std::string& getId() const; // функция, чтобы узнать номер клиента
    const std::string& getName() const; // функция, чтобы узнать имя клиента
    const std::vector<std::string>& getAccountNumbers() const; // функция, возвращающая номера счетов клиента
    void addAccount(const std::string& number); // функция для добавления счета клиенту
    bool owns(const std::string& number) const; // функция, проверяющая, принадлежит ли счет клиенту
};